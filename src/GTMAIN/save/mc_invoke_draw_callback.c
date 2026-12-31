/* Memory card screen: calls the screen's draw routine with its ordering table, position and shade. */
void mc_call_draw_callback(void (*draw)(int, int, int, int), int ot, int x, int y, int shade)
{
    draw(ot, x, y, shade);
}
