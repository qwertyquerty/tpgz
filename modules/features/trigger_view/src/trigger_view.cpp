#include "d/d_path.h"
#include "f_op/f_op_actor_tag.h"
#include "d/actor/d_a_alink.h"
#include "features/trigger_view/include/trigger_view.h"
#include "collision_view.h"
#include "trigger_view.h"
#include "tpgz_math.h"
#include "settings.h"
#include "d/d_com_inf_game.h"
#include "m_Do/m_Do_printf.h"
#include "f_pc/f_pc_name.h"
#include "f_op/f_op_actor_mng.h"
#include "JSystem/JMath/JMath.h"
#include "rels/include/defines.h"
#include "global_data.h"

#define COLOR_GOAT_LABEL 0x80FFD9FF
#define GOAT_LABEL_SIZE 10.0f

namespace TriggerViewer {

typedef void (*drawCallback)(fopAc_ac_c*);
void searchActorForCallback(s16 actorName, drawCallback callback) {
    node_class* node = g_fopAcTg_Queue.mpHead;
    fopAc_ac_c* actorData = NULL;

    for (int i = 0; i < g_fopAcTg_Queue.mSize; i++) {
        if (node != NULL) {
            create_tag_class* tag = (create_tag_class*)node;
            actorData = (fopAc_ac_c*)tag->mpTagData;

            // special check to run the callback on all valid actors if name is -1
            bool check_all_actors = actorName == -1;

            if (actorData != NULL && (actorData->base.base.name == actorName || check_all_actors) && callback != NULL) {
                callback(actorData);
            }
            node = node->mpNextNode;
        }
    }
}

void drawSceneExit(fopAc_ac_c* actor) {
    struct daScex_c : public fopAc_ac_c {
        /* 0x568 */ Mtx mMatrix;
    };
    daScex_c* scex = (daScex_c*)actor;

    cXyz points[8];
    points[0].set(-actor->scale.x, actor->scale.y, -actor->scale.z);
    points[1].set(actor->scale.x, actor->scale.y, -actor->scale.z);
    points[2].set(-actor->scale.x, actor->scale.y, actor->scale.z);
    points[3].set(actor->scale.x, actor->scale.y, actor->scale.z);
    points[4].set(-actor->scale.x, 0.0f, -actor->scale.z);
    points[5].set(actor->scale.x, 0.0f, -actor->scale.z);
    points[6].set(-actor->scale.x, 0.0f, actor->scale.z);
    points[7].set(actor->scale.x, 0.0f, actor->scale.z);

    mDoMtx_inverse(scex->mMatrix, mDoMtx_stack_c::get());
    mDoMtx_multVecArray(mDoMtx_stack_c::get(), points, points, 8);

    GXColor color = {0xFF, 0x00, 0xFF, g_geometryOpacity};
    dDbVw_drawCube8pXlu(points, color);
}

void drawNoChangeRoomTrigger(fopAc_ac_c* actor) {
    struct daNocrm_c : public fopAc_ac_c {

    /* 0x568 */ Mtx mMtx;
    /* 0x598 */ Mtx mInvMtx;
    /* 0x5C8 */ s8 mRoomNo[2];
    /* 0x5CA */ bool mRoomLoading;
    };

    daNocrm_c* nocrm = (daNocrm_c*)actor;

    cXyz points[8];
    points[0].set(-actor->scale.x, actor->scale.y, -actor->scale.z);
    points[1].set(actor->scale.x, actor->scale.y, -actor->scale.z);
    points[2].set(-actor->scale.x, actor->scale.y, actor->scale.z);
    points[3].set(actor->scale.x, actor->scale.y, actor->scale.z);
    points[4].set(-actor->scale.x, 0.0f, -actor->scale.z);
    points[5].set(actor->scale.x, 0.0f, -actor->scale.z);
    points[6].set(-actor->scale.x, 0.0f, actor->scale.z);
    points[7].set(actor->scale.x, 0.0f, actor->scale.z);

    mDoMtx_inverse(nocrm->mInvMtx, mDoMtx_stack_c::get());
    mDoMtx_multVecArray(mDoMtx_stack_c::get(), points, points, 8);

    GXColor color = {0x00, 0xFF, 0xFF, g_geometryOpacity};  // Different color to distinguish from scene exits
    dDbVw_drawCube8pXlu(points, color);
}

// this one could probably be made more accurate
void drawMidnaStop(fopAc_ac_c* actor) {
    struct daMidnaStop_c : public fopAc_ac_c {
        /* 0x568 */ u8 data[0x5C0 - 0x568];
        /* 0x5C0 */ f32 mRangeXZ;
        /* 0x5C4 */ f32 mRangeY;
    };
    daMidnaStop_c* mstop = (daMidnaStop_c*)actor;

    GXColor color = {0x4A, 0x36, 0xBA, g_geometryOpacity};
    dDbVw_drawCylinderXlu(mstop->current.pos, mstop->scale.x * 100.0f, mstop->scale.y, color, 1);
}

// used a large cylinder height to represent the xz check as accurately as possible
void drawPlumTag(fopAc_ac_c* actor) {
    struct daTagMyna2_c : public fopAc_ac_c {};

    daTagMyna2_c* plum_tag = (daTagMyna2_c*)actor;

    GXColor color = {0x00, 0xFF, 0x00, g_geometryOpacity};
    dDbVw_drawCylinderXlu(plum_tag->current.pos, plum_tag->scale.x * 100.0f, 1000000.0f, color, 1);
}

void drawPlummSearch(fopAc_ac_c* actor) {
    struct daNpc_myna2_c : public fopAc_ac_c {};

    GXColor color = {0xFF, 0x00, 0x00, g_geometryOpacity};
    const f32 search_dist = 500.0f;  // this is normally from HIO data
    dDbVw_drawCircleXlu(actor->attention_info.position, search_dist + 160.0f, color, 1, 12);
}

// this one might need to be improved? it matches the debug rom tho so idk
void drawSwitchArea(fopAc_ac_c* actor) {
    struct daSwc00_c : public fopAc_ac_c {
        /* 0x568 */ cXyz mStart;
        /* 0x574 */ cXyz mEnd;
        /* 0x580 */ u16 mEventID;
        /* 0x582 */ u8 mAction;
    };
    daSwc00_c* swc = (daSwc00_c*)actor;
    int shape_type = (fopAcM_GetParam(actor) >> 0x12) & 3;

    GXColor color = {0x00, 0x00, 0xFF, g_geometryOpacity};
    if (shape_type == 3) {
        dDbVw_drawCylinderXlu(swc->current.pos, JMAFastSqrt(swc->scale.x) - 30.0f, swc->scale.y,
                              color, 1);
    } else if (shape_type == 0) {
        cXyz size = swc->mEnd - swc->mStart;  // diameter
        size *= 0.5f;                         // radius

        cXyz pos = swc->mStart + size;  // base + radius = center point
        csXyz angle(swc->current.angle.x, swc->current.angle.y, swc->current.angle.z);
        dDbVw_drawCubeXlu(pos, size, angle, color);
    }
}

void drawEventArea(fopAc_ac_c* actor) {
    struct daTag_EvtArea_c : public fopAc_ac_c {
        /* 0x568 */ void* vtable;
        /* 0x56C */ u8 field_0x56c;
    };

    u8 type = (actor->shape_angle.z & 0xFF);
    if (type == 0xFF) {
        type = 0;
    }

    if (type == 15 || type == 16) {
        GXColor color = {0xFF, 0xFF, 0x00, g_geometryOpacity};
        cXyz points[8];
        points[0].set(-actor->scale.x, actor->scale.y, -actor->scale.z);
        points[1].set(actor->scale.x, actor->scale.y, -actor->scale.z);
        points[2].set(-actor->scale.x, actor->scale.y, actor->scale.z);
        points[3].set(actor->scale.x, actor->scale.y, actor->scale.z);
        points[4].set(-actor->scale.x, 0.0f, -actor->scale.z);
        points[5].set(actor->scale.x, 0.0f, -actor->scale.z);
        points[6].set(-actor->scale.x, 0.0f, actor->scale.z);
        points[7].set(actor->scale.x, 0.0f, actor->scale.z);

        mDoMtx_stack_c::transS(actor->home.pos.x, actor->home.pos.y, actor->home.pos.z);
        mDoMtx_stack_c::YrotS(actor->current.angle.y);
        mDoMtx_multVecArray(mDoMtx_stack_c::get(), points, points, 8);

        dDbVw_drawCube8pXlu(points, color);
    } else {
        GXColor outer_color = {0xFF, 0x00, 0x00, g_geometryOpacity};
        GXColor inner_color = {0x00, 0xFF, 0x00, g_geometryOpacity};
        cXyz pos = actor->current.pos;
        // no good way to draw on the ground, so just keep height around player level
        if (pos.y < ((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.GetGroundH()) {
            pos.y = ((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.GetGroundH() + 100.0f;
        }

        // idk the exact way the inner check is handled, so this is a rough approximation
        f32 inner_scale = 0.83f;
#ifdef WII_PLATFORM
        inner_scale = 0.98f;
#endif

        dDbVw_drawCircleXlu(pos, actor->scale.x * inner_scale, inner_color, 1, 20);
        dDbVw_drawCircleXlu(pos, actor->scale.x, outer_color, 1, 20);
    }
}

void drawEventTag(fopAc_ac_c* actor) {
    GXColor color = {0x00, 0xC8, 0xFF, g_geometryOpacity};
    u16 area_type = actor->home.angle.x & 0x8000;

    if (area_type == -0x8000) {
        cXyz points[8];

        cXyz start(actor->current.pos.x - (actor->scale.x * 0.5f), actor->current.pos.y,
                   actor->current.pos.z - (actor->scale.z * 0.5f));

        cXyz end(actor->current.pos.x + (actor->scale.x * 0.5f),
                 actor->current.pos.y + actor->scale.y,
                 actor->current.pos.z + (actor->scale.z * 0.5f));

        points[0].set(start.x, start.y, start.z);
        points[1].set(start.x, start.y, end.z);
        points[2].set(end.x, start.y, end.z);
        points[3].set(end.x, start.y, start.z);
        points[4].set(start.x, end.y, start.z);
        points[5].set(start.x, end.y, end.z);
        points[6].set(end.x, end.y, end.z);
        points[7].set(end.x, end.y, start.z);

        dDbVw_drawCube8pXlu(points, color);
    } else {
        cXyz pos = actor->current.pos;
        pos.y -= actor->scale.y;

        dDbVw_drawCylinderXlu(pos, actor->scale.x, actor->scale.y * 2, color, 1);
    }
}

void drawTWGate(fopAc_ac_c* actor) {
    GXColor color = {0xFF, 0xFF, 0xFF, g_geometryOpacity};
    dDbVw_drawCylinderXlu(actor->current.pos, actor->scale.x * 100.0f, actor->scale.y * 100.0f,
                          color, 1);
}

static uint8_t pathColorIndex = 0;

void drawPaths(dStage_dPath_c* paths) {
    static const GXColor colors[8] = {
        {0xFF, 0xFF, 0xFF}, {0x00, 0x00, 0x00}, {0xFF, 0x00, 0x00}, {0x00, 0xFF, 0x00},
        {0x00, 0x00, 0xFF}, {0xFF, 0xFF, 0x00}, {0xFF, 0x00, 0xFF}, {0x00, 0xFF, 0xFF},
    };

    cXyz cubeSize(30.0f, 30.0f, 30.0f);
    csXyz cubeAngle(0, 0, 0);

    for (int i = 0; i < paths->num; i++) {
        dPath* path = &paths->m_path[i];
        GXColor color = colors[(pathColorIndex++) & 7];
        color.a = g_geometryOpacity;
        cXyz a, b;

        // Draw a line back to the beginning if the path loops
        if (dPath_ChkClose(path) && path->m_num > 2) {
            a = path->m_points[0].m_position;
            b = path->m_points[path->m_num - 1].m_position;
            dDbVw_drawLineXlu(a, b, color, 1, 10);
        }

        // Iterate over all of the points of the path
        for (int j = 0; j < path->m_num - 1; j++) {
            a = path->m_points[j].m_position;
            b = path->m_points[j + 1].m_position;
            dDbVw_drawLineXlu(a, b, color, 1, 10);  // Param 3 is if z is enabled or not
            dDbVw_drawCubeXlu(a, cubeSize, cubeAngle, color);
        }
        dDbVw_drawCubeXlu(b, cubeSize, cubeAngle, color);  // Draw the cube for the end of the path
    }
}

void drawStagePaths() {
    dStage_dPath_c* stagePaths = g_dComIfG_gameInfo.play.mStageData.mPath2Info;
    if (stagePaths) {
        drawPaths(stagePaths);
    }
}

void drawCurrentRoomPaths() {
    daAlink_c* player = (daAlink_c*)dComIfGp_getPlayer(0);
    if (player == NULL) {
        return;
    }

    s32 roomNo = fopAcM_GetRoomNo(player);
    if (roomNo < 0 || roomNo >= 64) {
        return;
    }

    dStage_dPath_c* roomPaths = g_dComIfG_gameInfo.play.getRoomControl()->getStatusRoomDt(roomNo)->getPath2Inf();
    if (roomPaths) {
        drawPaths(roomPaths);
    }
}

void drawCheckpointTag(fopAc_ac_c* actor) {
    struct daTagChgRestart_c : public fopAc_ac_c {
        /* 0x568 */ cXyz mVertices[4];
    };
    daTagChgRestart_c* chk = (daTagChgRestart_c*)actor;
    
    GXColor color = {0x29, 0xF0, 0xFF, g_geometryOpacity};
    cXyz points[8];

    mDoMtx_stack_c::transS(actor->current.pos.x, actor->current.pos.y, actor->current.pos.z);
    mDoMtx_stack_c::YrotM(actor->current.angle.y);

    points[0] = chk->mVertices[0];
    points[1] = chk->mVertices[1];
    points[2] = chk->mVertices[3];
    points[3] = chk->mVertices[2];
    points[4] = chk->mVertices[0];
    points[5] = chk->mVertices[1];
    points[6] = chk->mVertices[3];
    points[7] = chk->mVertices[2];
    
    mDoMtx_multVecArray(mDoMtx_stack_c::get(), points, points, 8);
    // actor only checks XZ axis', so copy player y to keep it more accurate
    for (int i = 0; i < 8; i++) {
        points[i].y = dComIfGp_getPlayer(0)->current.pos.y;
    }

    for (int i = 0; i < 4; i++) {
        points[i].y += 1000.0f;
    }

    dDbVw_drawCube8pXlu(points, color);
}

void drawTransformDists(fopAc_ac_c* actor) {
    if (fopAcM_GetGroup(actor) == 4 && !fopAcM_CheckStatus(actor, 0x8000000)) {
        GXColor near_color = {0x00, 0xFF, 0x00, g_geometryOpacity};
        GXColor far_color = {0xFF, 0x00, 0x00, g_geometryOpacity};

        const f32 near_dist = 400.0f;
        const f32 far_dist = 5000.0f;
        
        dDbVw_drawCircleXlu(actor->eyePos, near_dist, near_color, 1, 20);
        dDbVw_drawCircleXlu(actor->eyePos, far_dist, far_color, 1, 20);

        const s16 view_range = 0x4000;

        cXyz offset(0.0f, 0.0f, far_dist);  // set line dist
        cXyz endpos;

        // draw one view range edge
        mDoMtx_stack_c::transS(actor->eyePos.x, actor->eyePos.y, actor->eyePos.z);
        mDoMtx_stack_c::YrotM(actor->shape_angle.y);
        mDoMtx_stack_c::YrotM(-view_range);
        mDoMtx_stack_c::multVec(&offset, &endpos);
        dDbVw_drawLineXlu(actor->eyePos, endpos, far_color, 1, 10);

        // draw other view range edge
        mDoMtx_stack_c::transS(actor->eyePos.x, actor->eyePos.y, actor->eyePos.z);
        mDoMtx_stack_c::YrotM(actor->shape_angle.y);
        mDoMtx_stack_c::YrotM(view_range);
        mDoMtx_stack_c::multVec(&offset, &endpos);
        dDbVw_drawLineXlu(actor->eyePos, endpos, far_color, 1, 10);

        // draw facing direction
        mDoMtx_stack_c::transS(actor->eyePos.x, actor->eyePos.y, actor->eyePos.z);
        mDoMtx_stack_c::YrotM(actor->shape_angle.y);
        mDoMtx_stack_c::multVec(&offset, &endpos);
        dDbVw_drawLineXlu(actor->eyePos, endpos, far_color, 1, 10);
    }
}

void drawAttentionDists(fopAc_ac_c* actor) {
    GXColor lock_color = {0x00, 0x00, 0xFF, g_geometryOpacity};
    GXColor talk_color = {0x00, 0xFF, 0x00, g_geometryOpacity};

    dist_entry* lock_inf = &dAttention_c::getDistTable(actor->attention_info.distances[fopAc_attn_LOCK_e]);
    dist_entry* talk_inf = &dAttention_c::getDistTable(actor->attention_info.distances[fopAc_attn_TALK_e]);
    cXyz& pos = actor->attention_info.position;

    if (fopAcM_GetGroup(actor) == 4) {
        dDbVw_drawCircleXlu(pos, lock_inf->mDistMax, lock_color, 1, 20);
        dDbVw_drawCircleXlu(pos, talk_inf->mDistMax, talk_color, 1, 20);
    }
}

void drawPurpleMistAvoid(fopAc_ac_c* actor) {
    struct kytag08_class : public fopAc_ac_c {
        u8 data[0x5AC - 0x568];
        /* 0x5AC */ cXyz mSize;
        /* 0x5B8 */ cXyz mAvoidPos;
        /* 0x5C4 */ cXyz mTargetAvoidPos;
        /* 0x5D0 */ f32 mSizeScale;
        /* 0x5D4 */ int mSizeTimer;
        /* 0x5D8 */ u8 field_0x5d8;
    };
    kytag08_class* tag = (kytag08_class*)actor;

    GXColor avoidColor = {0x00, 0xFF, 0x00, g_geometryOpacity};
    GXColor targetColor = {0xFF, 0x00, 0xFF, g_geometryOpacity};

    dDbVw_drawCircleXlu(tag->mAvoidPos, tag->mSize.x * 45.0f * tag->mSizeScale, avoidColor, 1, 20);

    cXyz cubeSize(10.0f, 10.0f, 10.0f);
    csXyz cubeAngle(0, 0, 0);

    dDbVw_drawCubeXlu(tag->mAvoidPos, cubeSize, cubeAngle, avoidColor);
    dDbVw_drawCubeXlu(tag->mTargetAvoidPos, cubeSize, cubeAngle, targetColor);
}

void drawLeeverData(fopAc_ac_c* actor) {
    struct e_rb_class : public fopAc_ac_c {
        u8 data[0xA66 - 0x568];
        /* 0xA66 */ u8 mIsChild;
        /* 0xA67 */ u8 field_0xa67;
        /* 0xA68 */ u8 mAppearRange;
        /* 0xA69 */ u8 mDisappearRange;
    };
    e_rb_class* leever = (e_rb_class*)actor;

    if (!leever->mIsChild) {
        GXColor color = {0xFF, 0x00, 0x00, g_geometryOpacity};
        GXColor color2 = {0x00, 0x00, 0xFF, g_geometryOpacity};

        cXyz pos(leever->current.pos);
        if (pos.y < ((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.GetGroundH()) {
            pos.y = ((daAlink_c*)dComIfGp_getPlayer(0))->mLinkAcch.GetGroundH() + 100.0f;
        }

        dDbVw_drawCircleXlu(pos, leever->mAppearRange * 100.0f, color, 1, 20);
        dDbVw_drawCircleXlu(pos, leever->mDisappearRange * 100.0f, color2, 1, 20);
    }
}

void drawShadowbeastDetect(fopAc_ac_c* actor) {
    struct e_s1_class : public fopAc_ac_c {
        u8 data[0x3064 - 0x0568];
        /* 0x3064 */ f32 mSearchRange;
    };

    e_s1_class* s1 = (e_s1_class*)actor;
    
    f32 posy = s1->current.pos.y + 30.0f;
    
    // home position circle
    cXyz home(actor->home.pos.x, posy, s1->home.pos.z);
    GXColor circleColor = {0x00, 0x00, 0xFF, g_geometryOpacity};
    dDbVw_drawCircleXlu(home, s1->mSearchRange, circleColor, 1, 20);

    // fov lines
    GXColor lineColor = {0xFF, 0xFF, 0x00, g_geometryOpacity};
    cXyz center = actor->current.pos;
    center.y = posy;
    f32 lineDistance = s1->mSearchRange;
    cXyz offset(0.0f, 0.0f, lineDistance);

    // edge 1
    mDoMtx_stack_c::transS(center.x, center.y, center.z);
    mDoMtx_stack_c::YrotM((s16)(s1->shape_angle.y + 0x7000));
    cXyz endpos1;
    mDoMtx_stack_c::multVec(&offset, &endpos1);
    dDbVw_drawLineXlu(center, endpos1, lineColor, 1, 10);

    // edge 2
    mDoMtx_stack_c::transS(center.x, center.y, center.z);
    mDoMtx_stack_c::YrotM((s16)(s1->shape_angle.y - 0x7000));
    cXyz endpos2;
    mDoMtx_stack_c::multVec(&offset, &endpos2);
    dDbVw_drawLineXlu(center, endpos2, lineColor, 1, 10);
}

void drawGoats(fopAc_ac_c* actor) {
    cXyz pos = actor->current.pos;
    if (pos.x < -10450.0f) {
        return; // in pen
    }
    cXyz home = actor->home.pos;
    pos.y += 150.0f; // put name above goat
    cXyz proj2d;
    mDoLib_project(&pos, &proj2d); // project 3d goat position to 2d screen position
    proj2d.x = proj2d.x - 26.0f; // center align
    if (proj2d.x < 0.0f || proj2d.x >= FB_WIDTH || proj2d.y < 0.0f || proj2d.y >= FB_HEIGHT) return;

    char name[20];
    switch ((int) home.x) {
        case -7852:
            sprintf(name, "[0] Jackie");
            break;
        case -7757:
            sprintf(name, "[0] Blake");
            break;
        case -7601:
            sprintf(name, "[0] Adam");
            break;
        case -5897:
            sprintf(name, "[1] Mackenzie");
            break;
        case -5992:
            sprintf(name, "[1] Alyssa");
            break;
        case -6068:
            sprintf(name, "[1] Claire");
            break;
        case -6120:
            sprintf(name, "[2] Johan");
            break;
        case -6559:
            sprintf(name, "[2] Tenma");
            break;
        case -8901:
            sprintf(name, "[3] Grayson");
            break;
        case -8753:
            sprintf(name, "[3] Pwincess");
            break;
        case -8667:
            sprintf(name, "[3] Alex");
            break;
        case -6425:
            sprintf(name, "[4] Michael");
            break;
        case -6220:
            sprintf(name, "[4] Jordan");
            break;
        case -6365:
            sprintf(name, "[4] Andrea");
            break;
        case -5115:
            sprintf(name, "[5] Rudo");
            break;
        case -5032:
            sprintf(name, "[5] Sarah");
            break;
        case -5232:
            sprintf(name, "[5] Megan");
            break;
        case -5391:
            sprintf(name, "[6] Wybie");
            break;
        case -5581:
            sprintf(name, "[6] Shoko");
            break;
        case -5684:
            sprintf(name, "[6] Noelle");
            break;

        default:
            sprintf(name, "[?] Unknown");
            break;
    }

    Font::GZ_drawStr(name, proj2d.x, proj2d.y, COLOR_GOAT_LABEL, GZ_checkDropShadows(), GOAT_LABEL_SIZE);
}

KEEP_FUNC void execute() {
    if (g_triggerViewFlags[VIEW_LOAD_ZONES].active) {
        searchActorForCallback(fpcNm_SCENE_EXIT_e, drawSceneExit);
        searchActorForCallback(fpcNm_NO_CHG_ROOM_e, drawNoChangeRoomTrigger);
    }

    if (g_triggerViewFlags[VIEW_MIDNA_STOPS].active) {
        searchActorForCallback(fpcNm_Tag_Mstop_e, drawMidnaStop);
    }

    if (g_triggerViewFlags[VIEW_SWITCH_AREAS].active) {
        searchActorForCallback(fpcNm_SWC00_e, drawSwitchArea);
    }

    if (g_triggerViewFlags[VIEW_EVENT_AREAS].active) {
        searchActorForCallback(fpcNm_TAG_EVENT_e, drawEventTag);
        searchActorForCallback(fpcNm_TAG_EVTAREA_e, drawEventArea);
        searchActorForCallback(fpcNm_TAG_MYNA2_e, drawPlumTag);
        searchActorForCallback(fpcNm_MYNA2_e, drawPlummSearch);
    }

    if (g_triggerViewFlags[VIEW_TW_GATES].active) {
        searchActorForCallback(fpcNm_Tag_TWGate_e, drawTWGate);
    }

    if (g_triggerViewFlags[VIEW_PATHS].active) {
        pathColorIndex = 0;
        drawStagePaths();
        drawCurrentRoomPaths();
    }

    if (g_triggerViewFlags[VIEW_CHG_RESTARTS].active) {
        searchActorForCallback(fpcNm_Tag_ChgRestart_e, drawCheckpointTag);
    }

    if (g_triggerViewFlags[VIEW_TRANSFORM_DISTS].active) {
        searchActorForCallback(-1, drawTransformDists);
    }

    if (g_triggerViewFlags[VIEW_ATTN_DISTS].active) {
        searchActorForCallback(-1, drawAttentionDists);
        searchActorForCallback(fpcNm_E_S1_e, drawShadowbeastDetect);
    }

    if (g_triggerViewFlags[VIEW_MIST_AVOID].active) {
        searchActorForCallback(fpcNm_KYTAG08_e, drawPurpleMistAvoid);
    }

    if (g_triggerViewFlags[VIEW_LEEVER_RANGE].active) {
        searchActorForCallback(fpcNm_E_RB_e, drawLeeverData);
    }
}

KEEP_FUNC void draw() {
    if (g_triggerViewFlags[VIEW_GOAT_NAMES].active) {
        searchActorForCallback(fpcNm_COW_e, drawGoats); // needs to be in draw loop
    }
}

}  // namespace TriggerViewer