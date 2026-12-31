#include "system/system_decls.h"
/* Memory card format on the given port, when its check status is 1 or 5. */
int mc_wait(void);
int mc_start_format(void);

int mc_format_card(int port)
{
    int status;

    mc_select_port(port);
    status = mc_wait();
    if (!(status == 1 || status == 5)) {
        return 0;
    }
    mc_start_format();
    return (unsigned char)((mc_wait() ^ 1) == 0);
}
