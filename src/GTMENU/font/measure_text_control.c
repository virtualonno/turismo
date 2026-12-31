#include "../page_layout_types.h"
#include "../gtmenu_domain_decls.h"

TextExtent measure_text_control(TextExtent extent, unsigned char code)
{
    unsigned short *metrics;
    int first_metric;
    int line_height;

    metrics = g_gtmenu_page_font_vmetrics;
    first_metric = *metrics++;
    line_height = *metrics + first_metric;
    if ((code & 0x80) == 0) {
        switch (code & 0x7f) {
        case 0x0e:
            extent.s.width = 0;
            break;
        case 0x35:
            if (extent.s.width == 0) {
                extent.s.height = line_height + extent.s.height;
            } else {
                extent.s.width = 0;
            }
            break;
        }
    }
    return extent;
}
