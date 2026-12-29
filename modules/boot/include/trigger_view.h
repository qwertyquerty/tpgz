#ifndef TPGZ_MODULES_BOOT_INCLUDE_TRIGGER_VIEW_H
#define TPGZ_MODULES_BOOT_INCLUDE_TRIGGER_VIEW_H
#include "types.h"

enum TriggerViewIndex {
    VIEW_ATTN_DISTS,
    VIEW_EVENT_AREAS,
    VIEW_LOAD_ZONES,
    VIEW_MIDNA_STOPS,
    VIEW_PATHS,
    VIEW_MIST_AVOID,
    VIEW_CHG_RESTARTS,
    VIEW_SWITCH_AREAS,
    VIEW_TRANSFORM_DISTS,
    VIEW_TW_GATES,
    VIEW_LEEVER_RANGE,
    VIEW_GOAT_NAMES,

    TRIGGER_VIEW_MAX,
};

struct TriggerViewItem {
    enum TriggerViewIndex id;
    bool active;
};

extern TriggerViewItem g_triggerViewFlags[TRIGGER_VIEW_MAX];

#endif
