/* Memory card screen: calls the screen's draw routine with its ordering table, position and shade. */
void mc_call_draw_callback(int draw, int ot, int x, int y, int shade)
{
    ((int (*)())draw)(ot, x, y, shade);
}
