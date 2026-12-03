void disp_begin_frame(int buffer_select);
void menu_dispatch_frame(void);
void menu_frame_step(int buffer_select)
{
    disp_begin_frame(buffer_select);
    menu_dispatch_frame();
}
