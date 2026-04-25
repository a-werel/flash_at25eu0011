/**
 * @file IExample.cpp
 * @author Name Surname (name.surname@noembedded.com)
 * @brief Description.
 * @copyright Copyright (c) 2026 noEmbedded
 */

#include <ne/FlashAt25u.h>
#include <ne/ISpi.h>

namespace ne {

FlashAt25u::FlashAt25u(ISpi& spi) : spi_{spi} {}

uint32_t FlashAt25u::size() const noexcept { return 0x20000u; }

uint32_t FlashAt25u::page() const noexcept { return 256; }

bool FlashAt25u::busy() const noexcept {
    uint8_t statusBuf_[2];
    statusBuf_[0] = 0x05u;
    ISpi::Transaction t[] = {{2u, statusBuf_, statusBuf_}};
    spi_.execute(t);
    return statusBuf_[1] & 0x01;
}

void FlashAt25u::sendWriteEnable() const noexcept {
    commandSequence commandWrite = 0x06;
    uint8_t length = 1u;
    uint8_t* emptyRxBuffer = nullptr;
    ISpi::Transaction writeEnableTransaction[1] = {{length, &commandWrite, emptyRxBuffer}};
    spi_.execute(writeEnableTransaction); 
}

void FlashAt25u::erase() noexcept {
    if (busy()) {
        return;
    } 
    
    sendWriteEnable();
    uint8_t cmd = 0x60;
    ISpi::Transaction t[1] = {{1u, &cmd, nullptr}};
    spi_.execute(t);
}

void FlashAt25u::erase(uint32_t offset) const noexcept {
    if (busy() || offset >= this->size()) {
        return;
    }

    sendWriteEnable();
    uint8_t cmd2[4] = {0x81u, static_cast<uint8_t>((offset >> 16) & 0xFF), static_cast<uint8_t>((offset >> 8) & 0xFF), static_cast<uint8_t>(offset & 0xFF)};
    ISpi::Transaction t{4u, cmd2, nullptr};
    ISpi::Transaction ts[1] = {t};
    spi_.execute(ts);
}

void FlashAt25u::write(uint32_t offset, uint32_t size, const uint8_t* pBuffer) const noexcept {
    if (busy() || offset >= this->size() || size == 0 || pBuffer == nullptr) {
        return;
    }

    uint32_t page_offset = offset & (page() - 1);
    size_t max_size = page() - page_offset;
    if (size > max_size) {
        size = max_size;
    }

    uint32_t available = this->size() - offset;
    if (size > available) {
        size = available;
    }

    sendWriteEnable();
    uint8_t cmd = 0x02;
    uint8_t cmds[4] = {cmd, static_cast<uint8_t>((offset >> 16) & 0xFF), static_cast<uint8_t>((offset >> 8) & 0xFF), static_cast<uint8_t>(offset & 0xFF)};
    ISpi::Transaction t1{4u, cmds, nullptr};
    ISpi::Transaction t2{size, pBuffer, nullptr};
    ISpi::Transaction ts[2] = {t1, t2};
    spi_.execute(ts);
}

void FlashAt25u::read(uint32_t offset, uint32_t size, uint8_t* pBuffer) const noexcept {
    if (offset >= this->size() || size == 0 || pBuffer == nullptr) {
        return;
    }

    uint32_t available = this->size() - offset;
    if (size > available) {
        size = available;
    }

    uint8_t cmd = 0x03;
    uint8_t cmds[4] = {cmd, static_cast<uint8_t>((offset >> 16) & 0xFF), static_cast<uint8_t>((offset >> 8) & 0xFF), static_cast<uint8_t>(offset & 0xFF)};
    ISpi::Transaction t1{4u, cmds, nullptr};
    ISpi::Transaction t2{size, nullptr, pBuffer};
    ISpi::Transaction ts[2] = {t1, t2};
    spi_.execute(ts);
}
};   // namespace ne