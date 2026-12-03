#ifdef VERSION_WEST
void shop_lists_clear();
void car_list_add_trade_garage();
void rebuild_garage_catalogs(void)
{
    shop_lists_clear();
    car_list_add_trade_garage();
}
#endif
