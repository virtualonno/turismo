/* Calls a menu header entry's draw routine with its ordering table and position. */
void call_draw_callback(int (*draw)(int, int, int, int, int), int ot, int x, int y, int fb_y, int t)
{
    draw(ot, x, y, fb_y, t);
}
