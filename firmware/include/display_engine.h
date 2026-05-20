#ifndef DISPLAY_ENGINE_H
#define DISPLAY_ENGINE_H

namespace DisplayEngine {
    /**
     * @brief Initialize SPI display hardware with DMA
     */
    void init();

    /**
     * @brief Transition to State 1: IDLE
     */
    void showIdle();

    /**
     * @brief Transition to State 2: RX_INCOMING
     */
    void showLoading();

    /**
     * @brief Transition to State 3: DISPLAY_PAYLOAD
     */
    void showPayload();

    /**
     * @brief Transition to State 4: FAULT_SYSTEM
     */
    void showError(const char* errorCode);
}

#endif // DISPLAY_ENGINE_H
