#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

namespace WifiManager {
    /**
     * @brief Connect to Wi-Fi network and authenticate with Supabase
     */
    bool connect();

    /**
     * @brief Polls or listens (via WebSockets) for new messages in Supabase
     */
    bool hasNewPayload();

    /**
     * @brief Downloads image/text from Supabase Storage bucket
     */
    bool downloadPayload();
}

#endif // WIFI_MANAGER_H
