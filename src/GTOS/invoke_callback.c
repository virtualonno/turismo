int invoke_callback(int (*fn)(void))
{
    return fn();
}
