#include <gtest/gtest.h>
#include <ne/FlashAt25u.h>
#include <ne/ISpi.h>
#include <vector>
#include <iostream>

using namespace ne;

struct SpiMock : public ISpi {
    struct SavedTransaction {
        std::size_t size;
        std::vector<uint8_t> txData;
    };

    std::vector<SavedTransaction> transactions;

    void execute_(ISpi::Transaction transaction[], std::size_t n) noexcept override {
        transactions.clear();
        for(std::size_t i = 0; i < n; ++i) {
            SavedTransaction st;
            st.size = transaction[i].size;
            if (transaction[i].pTxBuffer != nullptr && st.size > 0) {
                st.txData.clear();
                st.txData.resize(transaction[i].size);
                for (std::size_t j = 0; j < transaction[i].size; ++j) {
                    st.txData[j] = transaction[i].pTxBuffer[j];
                }
            }
            
            // // TUTAJ MOŻESZ TEŻ SYMULOWAĆ ODPOWIEDŹ URZĄDZENIA SPI:
            // if (transaction[i].pRxBuffer != nullptr && st.size > 1) {
            //     // Symulujemy, że Flash odpowiada "nie jestem zajęty" na drugim bajcie
            //     transaction[i].pRxBuffer[1] = 0x00; 
            // }

            transactions.push_back(st);
        }
    }
};


// TEST(FlashAt25u, test0) {
//     // struct SpiMock : public ISpi {
//     //     void execute(const Transaction& t) { return; }
//     // } spi;
//     FlashAt25u f = FlashAt25u(*reinterpret_cast<ISpi*>(0x12345678));
//     // ne::FlashAt25u f{spi};
//     EXPECT_EQ(f.size(), 0x19999u);
// }

// TEST(FlashAt25u, test_busy_bytes) {
//     SpiMock mockSpi = SpiMock();
//     FlashAt25u f = FlashAt25u(mockSpi);
//     f.busy();
//     std::cerr << mockSpi.transactions[0].pTxBuffer[0] << std::endl;
//     // EXPECT_EQ(mockSpi.transactions[0].size, 2u);
//     EXPECT_EQ(mockSpi.transactions[0].pTxBuffer[0], 0x05);
// }

TEST(FlashAt25u, test_busy_bytes) {
    SpiMock mockSpi;
    FlashAt25u f{mockSpi};
    
    f.busy();
    
    EXPECT_EQ(mockSpi.transactions[0].size, 2u);
    EXPECT_EQ(mockSpi.transactions[0].txData[0], 0x05); 
}

TEST(FlashAt25u, test_send_arbitrary_bytes) {
    SpiMock mockSpi;
    FlashAt25u f{mockSpi};
    uint8_t tx[4] = {0xDE, 0xAD, 0xBE, 0xEF};

    f.write(0u, sizeof(tx), tx);

    EXPECT_EQ(mockSpi.transactions[0].size, 4u);
    EXPECT_EQ(mockSpi.transactions[0].txData[0], 2u);
    EXPECT_EQ(mockSpi.transactions[0].txData[1], 0u);
    EXPECT_EQ(mockSpi.transactions[0].txData[2], 0u);
    EXPECT_EQ(mockSpi.transactions[0].txData[3], 0u);
}