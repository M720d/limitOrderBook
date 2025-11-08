enum class OrderType
{
    GoodTillCancel,
    FillAndKill
    // MarketOrder

    /*
    KEY TAKEAWAYS
    Fill or Kill (FOK) orders require the entire order to be executed immediately, or else be canceled.
    FOK orders combine all-or-none (AON) and immediate-or-cancel (IOC) order characteristics.
    These orders are typically used by active traders for large stock quantities.
    FOK aims to minimize price disruption by avoiding partial fills and quick cancellations.
    While not common, FOK orders provide a way to ensure large trades happen quickly or not at all.
    https://www.investopedia.com/terms/f/fok.asp
    */
};