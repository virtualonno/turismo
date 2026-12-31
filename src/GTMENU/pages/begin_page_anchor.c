#include "../page_node.h"
#include "../gtmenu_internal.h"
#include "../gtmenu_domain_decls.h"

typedef struct PageAnchorState {
    unsigned int flags;
    char pad_0[88];
    MenuNode *pending;
} PageAnchorState;

void begin_page_anchor(MenuNode *node)
{
    MenuPayload *data = node->data;
    PageAnchorState *state;
    MenuNode **pending;

    if (!data->active) {
        data->active = -1;
        state = (PageAnchorState *)&g_gtmenu_page_parse_flags;
        pending = &state->pending;
        *pending = node;
        state->flags |= 0x100;
    }
}

