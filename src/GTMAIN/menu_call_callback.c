int menu_call_callback(int (*fn)(void))
{
    return fn();
}
