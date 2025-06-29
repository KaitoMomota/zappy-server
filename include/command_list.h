#ifndef COMMAND_LIST_H_
    #define COMMAND_LIST_H_

    #include "command.h"
    #include "commands/forward.h"
    #include "commands/welcome.h"
    #include "commands/login_details.h"
    #include "commands/ok.h"
    #include "commands/ko.h"
    #include "commands/right.h"
    #include "commands/left.h"
    #include "commands/connect_nbr.h"
    #include "commands/take.h"
    #include "commands/set.h"
    #include "commands/fork.h"
    #include "commands/eject.h"
    #include "commands/push.h"
    #include "commands/inventory.h"
    #include "commands/look.h"
    #include "commands/broadcast.h"
    #include "commands/incantation.h"
    #include "commands/msz.h"
    #include "commands/bct.h"
    #include "commands/mct.h"
    #include "commands/tna.h"
    #include "commands/pnw.h"
    #include "commands/ppo.h"
    #include "commands/plv.h"
    #include "commands/pin.h"
    #include "commands/pex.h"
    #include "commands/pbc.h"
    #include "commands/pic.h"
    #include "commands/pie.h"
    #include "commands/pfk.h"
    #include "commands/pdr.h"
    #include "commands/pgt.h"
    #include "commands/pdi.h"
    #include "commands/enw.h"
    #include "commands/ebo.h"
    #include "commands/edi.h"
    #include "commands/sgt.h"
    #include "commands/sst.h"
    #include "commands/seg.h"
    #include "commands/smg.h"
    #include "commands/suc.h"
    #include "commands/sbp.h"
    #include "commands/dead.h"

    #define COMMAND_SIZE 44

static const command_t commands[COMMAND_SIZE + 1] = {
    {FORWARD_NAME, &forward_serialise, &forward_unserialise, &forward_execute,
        PLAYER_COMMAND, FORWARD_ID, FORWARD_TIME},
    {WELCOME_NAME, &welcome_serialise, 0, 0,
        PLAYER_COMMAND, WELCOME_ID, 0},
    {LOGIN_NAME, &login_serialise, 0, 0,
        PLAYER_COMMAND, LOGIN_ID, 0},
    {OK_NAME, &ok_serialise, 0, 0,
        PLAYER_COMMAND, OK_ID, 0},
    {KO_NAME, &ko_serialise, 0, 0,
        PLAYER_COMMAND, KO_ID, 0},
    {RIGHT_NAME, &right_serialise, &right_unserialise, &right_execute,
        PLAYER_COMMAND, RIGHT_ID, RIGHT_TIME},
    {LEFT_NAME, &left_serialise, &left_unserialise, &left_execute,
        PLAYER_COMMAND, LEFT_ID, LEFT_TIME},
    {CONNECT_NBR_NAME, &connect_nbr_serialise, &connect_nbr_unserialise,
        &connect_nbr_execute, PLAYER_COMMAND, CONNECT_NBR_ID, 0},
    {TAKE_NAME, &take_serialise, &take_unserialise, &take_execute,
        PLAYER_COMMAND, TAKE_ID, TAKE_TIME},
    {SET_NAME, &set_serialise, &set_unserialise, &set_execute,
        PLAYER_COMMAND, SET_ID, SET_TIME},
    {FORK_NAME, &fork_serialise, &fork_unserialise, &fork_execute,
        PLAYER_COMMAND, FORK_ID, FORK_TIME},
    {EJECT_NAME, &eject_serialise, &eject_unserialise, &eject_execute,
        PLAYER_COMMAND, EJECT_ID, EJECT_TIME},
    {PUSH_NAME, &push_serialise, 0, 0, PLAYER_COMMAND, PUSH_ID, 0},
    {INVENTORY_NAME, &inventory_serialise, &inventory_unserialise,
        &inventory_execute, PLAYER_COMMAND, INVENTORY_ID, INVENTORY_TIME},
    {LOOK_NAME, &look_serialise, &look_unserialise, &look_execute,
        PLAYER_COMMAND, LOOK_ID, LOOK_TIME},
    {BROADCAST_NAME, &broadcast_serialise, &broadcast_unserialise,
        &broadcast_execute, PLAYER_COMMAND, BROADCAST_ID, BROADCAST_TIME},
    {INCANTATION_NAME, &incantation_serialise, &incantation_unserialise,
        &incantation_execute, PLAYER_COMMAND, INCANTATION_ID,
        INCANTATION_TIME},
    {ELEVATION_UNDER_WAY, &elevation_under_way_serialise, 0, 0,
        PLAYER_COMMAND, ELEVATION_UNDER_WAY_ID, 0},
    {DEAD_NAME, &dead_serialise, 0, 0, PLAYER_COMMAND, DEAD_ID, 0},
    {MSZ_NAME, &msz_serialise, &msz_unserialise, &msz_execute,
        ADMIN_COMMAND, MSZ_ID, 0},
    {BCT_NAME, &bct_serialise, &bct_unserialise, &bct_execute,
        ADMIN_COMMAND, BCT_ID, 0},
    {MCT_NAME, &mct_serialise, &mct_unserialise, &mct_execute,
        ADMIN_COMMAND, MCT_ID, 0},
    {TNA_NAME, &tna_serialise, &tna_unserialise, &tna_execute,
        ADMIN_COMMAND, TNA_ID, 0},
    {PNW_NAME, &pnw_serialise, 0, 0, ADMIN_COMMAND, PNW_ID, 0},
    {PPO_NAME, &ppo_serialise, &ppo_unserialise, &ppo_execute,
        ADMIN_COMMAND, PPO_ID, 0},
    {PLV_NAME, &plv_serialise, &plv_unserialise, &plv_execute,
        ADMIN_COMMAND, PLV_ID, 0},
    {PIN_NAME, &pin_serialise, &pin_unserialise, &pin_execute,
        ADMIN_COMMAND, PIN_ID, 0},
    {PEX_NAME, &pex_serialise, 0, 0, ADMIN_COMMAND, PEX_ID, 0},
    {PBC_NAME, &pbc_serialise, 0, 0, ADMIN_COMMAND, PBC_ID, 0},
    {PIC_NAME, &pic_serialise, 0, 0, ADMIN_COMMAND, PIC_ID, 0},
    {PIE_NAME, &pie_serialise, 0, 0, ADMIN_COMMAND, PIE_ID, 0},
    {PFK_NAME, &pfk_serialise, 0, 0, ADMIN_COMMAND, PFK_ID, 0},
    {PDR_NAME, &pdr_serialise, 0, 0, ADMIN_COMMAND, PDR_ID, 0},
    {PGT_NAME, &pgt_serialise, 0, 0, ADMIN_COMMAND, PGT_ID, 0},
    {PDI_NAME, &pdi_serialise, 0, 0, ADMIN_COMMAND, PDI_ID, 0},
    {ENW_NAME, &enw_serialise, 0, 0, ADMIN_COMMAND, ENW_ID, 0},
    {EBO_NAME, &ebo_serialise, 0, 0, ADMIN_COMMAND, EBO_ID, 0},
    {EDI_NAME, &edi_serialise, 0, 0, ADMIN_COMMAND, EDI_ID, 0},
    {SGT_NAME, &sgt_serialise, &sgt_unserialise, &sgt_execute,
        ADMIN_COMMAND, SGT_ID, 0},
    {SST_NAME, &sst_serialise, &sst_unserialise, &sst_execute,
        ADMIN_COMMAND, SST_ID, 0},
    {SEG_NAME, &seg_serialise, 0, 0, ADMIN_COMMAND, SEG_ID, 0},
    {SMG_NAME, &smg_serialise, 0, 0, ADMIN_COMMAND, SMG_ID, 0},
    {SUC_NAME, &suc_serialise, 0, 0, ADMIN_COMMAND, SUC_ID, 0},
    {SBP_NAME, &sbp_serialise, 0, 0, ADMIN_COMMAND, SBP_ID, 0},
    {0}
};

#endif /* !COMMAND_LIST_H_ */
