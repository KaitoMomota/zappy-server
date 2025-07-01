# Zappy Server

The server of Zappy, a multiplayer network game we made as a team. AI players live on a small planet shaped like a torus, gather resources, lay eggs to bring in teammates and perform rituals to level up. The first team to get 6 players to the max level wins, and a graphical client shows everything live.

I wrote the whole server, in C, with no external library.

- one `poll()` loop, no threads
- a timed event system for actions, hunger and resource spawning
- a generic command system shared by the AI and the GUI protocols
- partial reads are buffered, so a command can arrive one byte at a time
- at most 10 pending commands per player
- dead players get told they're dead, and the GUI gets the winning team before the server closes

## Team

| | |
| --- | --- |
| Server | [KaitoMomota](https://github.com/KaitoMomota) |
| Graphical client | [ManiGillier](https://github.com/ManiGillier), [Boo-cher](https://github.com/Boo-cher) |
| AI | [hugopoggetti](https://github.com/hugopoggetti) |

## Build

Linux, gcc:

```sh
make
./zappy_server -p <port> -x <width> -y <height> -n <team1> <team2> ... -c <clients> -f <freq>
```

| Option | |
| --- | --- |
| `-p` | port |
| `-x`, `-y` | map size (10 minimum) |
| `-n` | team names |
| `-c` | players allowed per team at the start |
| `-f` | game speed, from 1 to 10000 |

You can try it with `nc localhost <port>`, then send a team name.

## How it works

### Command System

```C
struct command_s {
    char *commandName;
    char *(*serialise)(void *);
    int (*unserialise)(char **, void **);
    int (*execute)(void *, poll_manager_t *, server_t *, client_target_t *);
    enum CommandType commandType;
    int packetId;
    int executeTime;
};
```

Each command has:

- commandName: The name (e.g., "Broadcast").
- serialise: Returns what the command should write, it takes a void * (which can be any pointer of any data) in order to compute what to send
- unserialise: Sends what the client sent as a char ** (e.g ["Broadcast", "Hello"]) and allows to set a corresponding `data`
If unserialise returns 0 then the command arguments were invalid. If it returns 1, then the command could be parsed.
- execute: Runs the command logic using the `data`.
- commandType: ADMIN is for GUI COMMANDS, and PLAYER is for IA commands
- packetId: A unique ID for each packet
- executeTime: How many ticks should the command take to be executed.

### Command Definition

All commands should be defined in `command_list.h`, and their packetId MUST be defined in `command.h`

### Execution System

For a command to be executed, it is first getting unserialised
If unserialised returns 0, the command is not getting executed
If unserialised returns 1, the resulting `data` of the function is then used in the `execute` function.

N.B: `unserialise` can return 1 without setting `data` to anything.
`execute` then MUST not use `data` as it is `NULL`.

### Send System

In order to send a command, we use this function

```C
int client_send(poll_manager_t *pollManager, client_t *client, int packetId,
    void *data)
```

It takes a client which the packet will be sent to, a `packetId` of a defined command in `command_list.h`
and a `data`. It invokes the `serialise` function of the `packetId` packet with `data` and adds the
resulting string to the client "send buffer"

The first argument `pollManager` is simply the current array of `pollfd` of the server. It is
used to change the client flags into `POLLIN | POLLOUT` when something is being sent.

When a "send buffer" of a client is empty, its flag is getting set back to `POLLIN` only.

### Event System

Each client and the server has an `EventQueue`

An `EventQueue` is a queue able to hold multiple `Event`s

An `Event` is defined like this:

```C
struct event_s {
    event_data_t data;
    void (*eventMethod)(event_data_t *, poll_manager_t *, server_t *,
        client_t **);
    int executeInCpy;
    int executeIn;
    struct event_s *next;
    struct event_s *prev;
};
typedef struct event_s event_t;
```

with `event_data_t` being:

```C
enum EventType {
    ONE_TIME_THING, ETERNAL
};

struct event_data_s {
    void *data;
    enum EventType eventType;
};
typedef struct event_data_s event_data_t;
```

- `data` allows to hold a custom pointer for the event to be executed with. It also contains a EventType
- An Event can be of two types: `ETERNAL, ONE_TIME_THING`.
An `ETERNAL` Event is not being removed after being executed. A `ONE_TIME_THING` event is being removed after its execution.
- The `eventMethod` is the method that is being called after a set amount of time (which represents the execution of the evnt itself)
- The `executeIn` represented in milliseconds is in how much time the event will be executed. The `executeInCpy` is a copy of this variable
at the time the event was created as executeIn might decrease overtime until it is equal to `0` which means the event should be executed.
It allows for `executeIn` to be set again to its initial value if the event is of type `ETERNAL` for it to happen again.
- The `next` and `prev` allows to hold multiple events.

An `EventQueue` itself can also be of two types: `ONE_BY_ONE`, `ALL`

A `ONE_BY_ONE` queue executes all of its event once at a time in its queue
An `ALL` queue execute all of its event at the same time

If we have the following queue: `[Forward: 3500ms, Left: 3500ms, Look: 200ms]`

In a `ONE_BY_ONE` queue only `Forward` will be executed in `3500ms`. After `Forward` was executed, `Left`
will be executed in `3500ms` and finally `Look` in `200ms`.

In a `ALL` queue `Look` is the first event to be executed in `200ms`. Then
`Forward` and `Left` will be executed at the same time in `3500-200ms`=`3300ms`

This system allows to create `Timings` within the `Zappy Server`.

An `EventQueue` that has been created MUST always be added to the `event_queue_manager_t` with:

```C
event_queue_t *create_event_queue(event_queue_manager_t **manager,
    enum EventQueueType type)
```

`event_queue_manager_t` will then hold the list of all the created `EventQueue`s

A multitude of functions allows for those event to be executed at the right time in the future

As the server is using `poll` we have to determinate which timeout to use

The smallest event `executeIn` is getting chosen as the timeout.

- For an `ALL` queue, all the event `executeIn` will be taken into account to determine it
- For a `ONE_BY_ONE` queue, only the front even will be taken into account.

```C
event_t *get_closest_event(event_queue_manager_t *eventManager)
```

A C clock with `clock_gettime(CLOCK_MONOTONIC, &...);` is getting started before using `poll` and is getting stopped after `poll`.
We then calculate the time the poll actually took in ms, and reduce all of the events `executeIn` with that time

```C
void event_remove_time(event_queue_manager_t *eventManager, int time)
```

- For an `ALL` queue, all the `executeIn` events in the queue will be subtracted by `time`
- For a `ONE_BY_ONE` queue, only the front event will be subtracted by `time`

After every single event `executeIn` was correctly updated. We executed all the events that should be happening (If their `executeIn` is equal to 0)

In order to do so:

```C
void events_execute(event_queue_manager_t *eventManager,
    server_t *server, client_t **clients, poll_manager_t *pm);
```

The `eventMethod` of the event is then invoked.
