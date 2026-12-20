#include "Z2AudioLib/Z2StatusMgr.h"
#include "d/actor/d_a_alink.h"
#include "d/actor/d_a_horse.h"
#include "d/actor/d_a_obj_mgate.h"
#include "utils/link.h"
#include <cstdio>
#include "pos_settings.h"
#include "settings.h"
#include "d/d_com_inf_game.h"
#include "m_Do/m_Do_audio.h"
#include "tools.h"
#include "rels/include/defines.h"
#include "commands.h"

#include "f_op/f_op_actor_mng.h"
#include "f_op/f_op_actor_iter.h"
#include "f_op/f_op_actor_tag.h"

typedef bool (*predicate_t)(fopAc_ac_c&);

fopAc_ac_c* find_actor1(predicate_t const& predicate) {
    if (predicate == NULL) {
        return NULL;
    }
    node_class* node = g_fopAcTg_Queue.mpHead;
    fopAc_ac_c* actorData = NULL;
    for (int i = 0; i < g_fopAcTg_Queue.mSize; i++) {
        if (node != NULL) {
            create_tag_class* tag = (create_tag_class*)node;
            fopAc_ac_c* tmpData = (fopAc_ac_c*)tag->mpTagData;
            if (predicate(*tmpData)) {
                actorData = tmpData;
                break;
            }
            node = node->mpNextNode;
        }
    }
    return actorData;
}

#if defined(WII_NTSCU_10) || defined(WII_PAL)
#define GATE_ID 98
#else
#define GATE_ID 100
#endif

static bool isOrdonGate(fopAc_ac_c& act) {
    return act.base.base.name == GATE_ID && act.base.base.parameters == 0x00000121;
}

KEEP_FUNC void GZ_displayLinkInfo() {
    if (!GZStng_getData(STNG_TOOLS_LINK_DEBUG, false)) {
        return;
    }
    char time[14] = {0};
    snprintf(time, sizeof(time), "time: %02d:%02d", Z2GetStatusMgr()->mHour,
             Z2GetStatusMgr()->mMinute);
    Vec2 spriteOffset = GZ_getSpriteOffset(STNG_SPRITES_DEBUG_INFO);
    Font::GZ_drawStr(time, spriteOffset.x, spriteOffset.y, 0xFFFFFFFF, GZ_checkDropShadows());

    if (dComIfGp_getPlayer(0)) {
        char link_angle[22];
        char y_angle[22];
        char link_speed[22];
        char link_x[22];
        char link_y[22];
        char link_z[22];
        char link_action[22];
        char ground_angle[22];
        char collision_flags[22];
        char demo_mode[22];
        char ordon_gate_phase[22];

        snprintf(link_angle, sizeof(link_angle), "angle: %d",
                 (uint16_t)dComIfGp_getPlayer(0)->shape_angle.y);
        snprintf(y_angle, sizeof(y_angle), "y-angle: %d", ((daAlink_c*)dComIfGp_getPlayer(0))->mBodyAngle.x);
        snprintf(link_speed, sizeof(link_speed), "speed: %.4f", dComIfGp_getPlayer(0)->speedF);
        snprintf(link_x, sizeof(link_x), "x-pos: %.4f", dComIfGp_getPlayer(0)->current.pos.x);
        snprintf(link_y, sizeof(link_y), "y-pos: %.4f", dComIfGp_getPlayer(0)->current.pos.y);
        snprintf(link_z, sizeof(link_z), "z-pos: %.4f", dComIfGp_getPlayer(0)->current.pos.z);
        snprintf(link_action, sizeof(link_action), "action: %d", ((daAlink_c*)dComIfGp_getPlayer(0))->mProcID);

        s16 slope;        
        if (((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.ChkGroundHit()) {
            slope = ((daAlink_c*)dComIfGp_getPlayer(0))->getGroundAngle(&((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.m_gnd, dComIfGp_getPlayer(0)->current.angle.y);
        } else {
            slope = 0;
        }

        daObjMGate_c* gate = static_cast<daObjMGate_c*>(find_actor1(isOrdonGate));

        if (gate != NULL) {
            int counter = *reinterpret_cast<int*>(reinterpret_cast<u8*>(gate) + 0x5C8);
            //mGateSwingMultiplier * cM_ssin(mCounter * 4000);
            f32 mult = cM_ssin(counter * 4000);
            snprintf(ordon_gate_phase, sizeof(ordon_gate_phase), "gate phase: %.2f", mult);
        } else {
            snprintf(ordon_gate_phase, sizeof(ordon_gate_phase), "gate phase: n/a");
        }
    
        snprintf(ground_angle, sizeof(ground_angle), "slope: %d", slope);

        u32 acch_flags = *reinterpret_cast<u32*>(reinterpret_cast<u8*>(&((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch) + 0x2C);
        snprintf(collision_flags, sizeof(collision_flags), "acch: %08X", (unsigned int)acch_flags);

        u32 mDemoMode = ((daAlink_c*)dComIfGp_getPlayer(0))->getDemoMode();
        snprintf(demo_mode, sizeof(demo_mode), "demo: %d", (int)mDemoMode);

        Font::GZ_drawStr(link_angle, spriteOffset.x,
                         spriteOffset.y + 20.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(y_angle, spriteOffset.x,
                         spriteOffset.y + 40.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_speed, spriteOffset.x,
                         spriteOffset.y + 60.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_x, spriteOffset.x,
                         spriteOffset.y + 80.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_y, spriteOffset.x,
                         spriteOffset.y + 100.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_z, spriteOffset.x,
                         spriteOffset.y + 120.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(ordon_gate_phase, spriteOffset.x,
                         spriteOffset.y + 140.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
            
        if (GZ_checkAdvancedMode()) {
            Font::GZ_drawStr(link_action, spriteOffset.x,
                            spriteOffset.y + 140.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr(ground_angle, spriteOffset.x,
                            spriteOffset.y + 160.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr(collision_flags, spriteOffset.x,
                            spriteOffset.y + 180.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr(demo_mode, spriteOffset.x,
                            spriteOffset.y + 200.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
        }
    } else {
        Font::GZ_drawStr("angle: n/a", spriteOffset.x,
                         spriteOffset.y + 20.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr("y-angle: n/a", spriteOffset.x,
                         spriteOffset.y + 40.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr("speed: n/a", spriteOffset.x,
                         spriteOffset.y + 60.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr("x-pos: n/a", spriteOffset.x,
                         spriteOffset.y + 80.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr("y-pos: n/a", spriteOffset.x,
                         spriteOffset.y + 100.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr("z-pos: n/a", spriteOffset.x,
                         spriteOffset.y + 120.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());

        if (GZ_checkAdvancedMode()) {
            Font::GZ_drawStr("action: n/a", spriteOffset.x,
                            spriteOffset.y + 140.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr("slope: n/a", spriteOffset.x,
                            spriteOffset.y + 160.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr("acch: n/a", spriteOffset.x,
                            spriteOffset.y + 180.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
            Font::GZ_drawStr("demo: n/a", spriteOffset.x,
                            spriteOffset.y + 200.0f, 0xFFFFFFFF,
                            GZ_checkDropShadows());
        }
    }
}

KEEP_FUNC void GZ_displayStageInfo() {
    if (!GZStng_getData(STNG_TOOLS_STAGE_INFO, false)) {
        return;
    }

    Vec2 spriteOffset = GZ_getSpriteOffset(STNG_SPRITES_STAGE_INFO);

    char cur_stage[32];
    char cur_room[16];
    char cur_point[16];
    char cur_layer[16];

    snprintf(cur_stage, sizeof(cur_stage), "Stage: %s", g_dComIfG_gameInfo.play.getStartStageName());
    snprintf(cur_room, sizeof(cur_room), "Room: %d", dComIfGp_roomControl_getStayNo());
    snprintf(cur_point, sizeof(cur_point), "Point: %d", g_dComIfG_gameInfo.play.getStartStagePoint());
    snprintf(cur_layer, sizeof(cur_layer), "Layer: %d", dComIfG_play_c::getLayerNo(0));

    Font::GZ_drawStr(cur_stage, spriteOffset.x,
                        spriteOffset.y + 20.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
    Font::GZ_drawStr(cur_room, spriteOffset.x,
                        spriteOffset.y + 40.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
    Font::GZ_drawStr(cur_point, spriteOffset.x,
                        spriteOffset.y + 60.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
    Font::GZ_drawStr(cur_layer, spriteOffset.x,
                        spriteOffset.y + 80.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());


    char save_stage[32];
    char save_room[24];
    char save_point[24];

    snprintf(save_stage, sizeof(save_stage), "Save Stage: %s", g_dComIfG_gameInfo.info.getPlayer().getPlayerReturnPlace().getName());
    snprintf(save_room, sizeof(save_room), "Save Room: %d", g_dComIfG_gameInfo.info.getPlayer().getPlayerReturnPlace().getRoomNo());
    snprintf(save_point, sizeof(save_point), "Save Point: %d", g_dComIfG_gameInfo.info.getPlayer().getPlayerReturnPlace().getPlayerStatus());

    Font::GZ_drawStr(save_stage, spriteOffset.x + 150.0f,
                        spriteOffset.y + 20.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
    Font::GZ_drawStr(save_room, spriteOffset.x + 150.0f,
                        spriteOffset.y + 40.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
    Font::GZ_drawStr(save_point, spriteOffset.x + 150.0f,
                        spriteOffset.y + 60.0f, 0xFFFFFFFF,
                        GZ_checkDropShadows());
}

KEEP_FUNC void GZ_setTunicColor() {
    static int16_t cycle_r = 0;
    static int16_t cycle_g = 0;
    static int16_t cycle_b = 0;

    if (dComIfGp_getPlayer(0)) {
        int16_t r = 0;
        int16_t g = 0;
        int16_t b = 0;

        switch (g_tunic_color) {
        case GREEN:
        default:
            r = 0x10;
            g = 0x10;
            b = 0x10;
            break;
        case BLUE:
            r = 0x00;
            g = 0x08;
            b = 0x20;
            break;
        case RED:
            r = 0x18;
            g = 0x00;
            b = 0x00;
            break;
        case ORANGE:
            r = 0x20;
            g = 0x10;
            b = 0x00;
            break;
        case YELLOW:
            r = 0x20;
            g = 0x20;
            b = 0x00;
            break;
        case WHITE:
            r = 0x20;
            g = 0x1C;
            b = 0x20;
            break;
        case CYCLE:
            if (cycle_r < 0x0010 && (cycle_g == 0x0000 && cycle_b == 0x0000)) {
                cycle_r += 0x0001;
            } else if (cycle_g < 0x0010 && (cycle_b == 0x0000 && cycle_r == 0x0010)) {
                cycle_g += 0x0001;
            } else if (cycle_b < 0x0010 && (cycle_g == 0x0010 && cycle_r == 0x0010)) {
                cycle_b += 0x0001;
            } else if (cycle_r > 0x0000 && (cycle_g == 0x0010 && cycle_b == 0x0010)) {
                cycle_r -= 0x0001;
            } else if (cycle_g > 0x0000 && (cycle_b == 0x0010 && cycle_r == 0x0000)) {
                cycle_g -= 0x0001;
            } else {
                cycle_b -= 0x0001;
            }

            r = cycle_r;
            g = cycle_g;
            b = cycle_b;
            break;
        }

        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[0].r = r - 0x10;
        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[0].g = g - 0x10;
        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[0].b = b - 0x10;
        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[1].r = r - 0x10;
        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[1].g = g - 0x10;
        ((daAlink_c*)dComIfGp_getPlayer(0))->field_0x32a0[1].b = b - 0x10;
    }
}

KEEP_FUNC void GZ_displayDisplacementInfo() {
    if (!GZStng_getData(STNG_TOOLS_DISPLACEMENT, false)) {
        return;
    }

    Vec2 spriteOffset = GZ_getSpriteOffset(STNG_SPRITES_DISPLACEMENT);

    daAlink_c* player = (daAlink_c*)dComIfGp_getPlayer(0);

    if (player) {
        char angle_disp[22];
        char link_x_disp[22];
        char link_y_disp[22];
        char link_z_disp[22];
        char link_xz_disp[22];
        char link_xyz_disp[22];

        snprintf(angle_disp, sizeof(angle_disp), "da: %d", player->shape_angle.y - sSavePlayerAngle);
        snprintf(link_x_disp, sizeof(link_x_disp), "dx: %.4f", player->current.pos.x - sSavePlayerPos.x);
        snprintf(link_y_disp, sizeof(link_y_disp), "dy: %.4f", player->current.pos.y - sSavePlayerPos.y);
        snprintf(link_z_disp, sizeof(link_z_disp), "dz: %.4f", player->current.pos.z - sSavePlayerPos.z);
        snprintf(link_xz_disp, sizeof(link_xz_disp), "dxz: %.4f", 
            sqrt(
                ((double)player->current.pos.x - (double)sSavePlayerPos.x) * ((double)player->current.pos.x - (double)sSavePlayerPos.x) + 
                ((double)player->current.pos.z - (double)sSavePlayerPos.z) * ((double)player->current.pos.z - (double)sSavePlayerPos.z)
            )
        );
        snprintf(link_xyz_disp, sizeof(link_xyz_disp), "dxyz: %.4f", 
            sqrt(
                ((double)player->current.pos.x - (double)sSavePlayerPos.x) * ((double)player->current.pos.x - (double)sSavePlayerPos.x) + 
                ((double)player->current.pos.y - (double)sSavePlayerPos.y) * ((double)player->current.pos.y - (double)sSavePlayerPos.y) + 
                ((double)player->current.pos.z - (double)sSavePlayerPos.z) * ((double)player->current.pos.z - (double)sSavePlayerPos.z)
            )
        );

        Font::GZ_drawStr(angle_disp, spriteOffset.x,
                         spriteOffset.y, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_x_disp, spriteOffset.x,
                         spriteOffset.y + 20.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_y_disp, spriteOffset.x,
                         spriteOffset.y + 40.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_z_disp, spriteOffset.x,
                         spriteOffset.y + 60.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_xz_disp, spriteOffset.x,
                         spriteOffset.y + 80.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
        Font::GZ_drawStr(link_xyz_disp, spriteOffset.x,
                         spriteOffset.y + 100.0f, 0xFFFFFFFF,
                         GZ_checkDropShadows());
    }
}

KEEP_FUNC void GZ_displayEponaInfo() {
    if (!GZStng_getData(STNG_TOOLS_EPONA_DEBUG, false)) {
        return;
    }

    Vec2 spriteOffset = GZ_getSpriteOffset(STNG_SPRITES_EPONA_INFO);
    const int lineLength = 23;

    char epona_x[lineLength];
    char epona_y[lineLength];
    char epona_z[lineLength];
    char epona_angle[lineLength];
    char epona_speed[lineLength];
    char epona_anm_frame_0[lineLength];
    char epona_anm_frame_1[lineLength];
    char epona_anm_frame_2[lineLength];

    daHorse_c* horse_p = dComIfGp_getHorseActor();
    if (horse_p) {
        snprintf(epona_x, sizeof(epona_x), "epona-x: %.4f", horse_p->current.pos.x);
        snprintf(epona_y, sizeof(epona_y), "epona-y: %.4f", horse_p->current.pos.y);
        snprintf(epona_z, sizeof(epona_z), "epona-z: %.4f", horse_p->current.pos.z);
        snprintf(epona_angle, sizeof(epona_angle), "epona-angle: %d", (uint16_t)horse_p->shape_angle.y);
        snprintf(epona_speed, sizeof(epona_speed), "epona-speed: %.4f", horse_p->speedF);
        snprintf(epona_anm_frame_0, sizeof(epona_anm_frame_0), "epona-anm-frame-0: %d", (uint16_t)horse_p->getAnmFrame(0));
        snprintf(epona_anm_frame_1, sizeof(epona_anm_frame_1), "epona-anm-frame-1: %d", (uint16_t)horse_p->getAnmFrame(1));
        snprintf(epona_anm_frame_2, sizeof(epona_anm_frame_2), "epona-anm-frame-2: %d", (uint16_t)horse_p->getAnmFrame(2));
    } else {
        snprintf(epona_x, sizeof(epona_x), "epona-x: n/a");
        snprintf(epona_y, sizeof(epona_y), "epona-y: n/a");
        snprintf(epona_z, sizeof(epona_z), "epona-z: n/a");
        snprintf(epona_angle, sizeof(epona_angle), "epona-angle: n/a");
        snprintf(epona_speed, sizeof(epona_speed), "epona-speed: n/a");
        snprintf(epona_anm_frame_0, sizeof(epona_anm_frame_0), "epona-anm-frame-0: n/a");
        snprintf(epona_anm_frame_1, sizeof(epona_anm_frame_1), "epona-anm-frame-1: n/a");
        snprintf(epona_anm_frame_2, sizeof(epona_anm_frame_2), "epona-anm-frame-2: n/a");
    }

    Font::GZ_drawStr(epona_x, spriteOffset.x,
                    spriteOffset.y + 0.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_y, spriteOffset.x,
                    spriteOffset.y + 20.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_z, spriteOffset.x,
                    spriteOffset.y + 40.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_angle, spriteOffset.x,
                    spriteOffset.y + 60.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_speed, spriteOffset.x,
                    spriteOffset.y + 80.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_anm_frame_0, spriteOffset.x,
                    spriteOffset.y + 100.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_anm_frame_1, spriteOffset.x,
                    spriteOffset.y + 120.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
    Font::GZ_drawStr(epona_anm_frame_2, spriteOffset.x,
                    spriteOffset.y + 140.0f, 0xFFFFFFFF,
                    GZ_checkDropShadows());
}
