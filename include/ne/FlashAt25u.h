#pragma once

/**
 * @file FlashAt25u.h
 * @author Adrian Werel (name.surname@noembedded.com)
 * @brief Description.
 * @copyright Copyright (c) 2026 noEmbedded
 */

#include <ne/IFlash.h>
#include <ne/ISpi.h>
namespace ne {

class FlashAt25u : public IFlash {
public:
    FlashAt25u(ISpi& spi);
    uint32_t size() const noexcept override;
    uint32_t page() const noexcept override;
    bool busy() const noexcept override;
    void erase() noexcept override;
    void erase(uint32_t offset) const noexcept override;
    void write(uint32_t offset, uint32_t size, const uint8_t* pBuffer) const noexcept override;
    void read(uint32_t offset, uint32_t size, uint8_t* pBuffer) const noexcept override;

private:
    using commandSequence = uint8_t;
    void sendWriteEnable() const noexcept;
    ISpi& spi_;
};

};   // namespace ne