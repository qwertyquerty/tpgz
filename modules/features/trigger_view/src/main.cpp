#include <main.h>
#include "features/trigger_view/include/trigger_view.h"
#include "rels/include/cxx.h"
#include "events/pre_loop_listener.h"
#include "events/draw_listener.h"

namespace tpgz {
namespace modules {
void main() {
    g_PreLoopListener->addListener(TriggerViewer::execute);
    g_drawListener->addListener(TriggerViewer::draw);
}
void exit() {
    g_PreLoopListener->removeListener(TriggerViewer::execute);
    g_drawListener->removeListener(TriggerViewer::draw);
}

}
}  // namespace tpgz::modules