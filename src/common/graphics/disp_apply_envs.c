void disp_put_disp_env(int use_back);
void disp_put_draw_env(int use_back);

void disp_apply_envs(void)
{
    disp_put_disp_env(0);
    disp_put_draw_env(1);
}
