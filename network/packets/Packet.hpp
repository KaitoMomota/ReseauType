#ifndef PACKET_HPP_
    #define PACKET_HPP_

    #include <iostream>
    #include <cstdint>
    #include <cstring>
    #include <queue>
    #include <memory>
    #include <arpa/inet.h>

    #define MAX_STRING_SIZE 256

    #define make_copy(TYPE) std::make_shared<TYPE>(*this)
    #define create_packet(TYPE, ...) std::make_shared<TYPE>(__VA_ARGS__)

template <typename T, std::size_t S>
union ByteWriter {
    T value;
    uint8_t bytes[S];
};

enum PacketId {
    C_AUTHENTICATION_PACKET,
    S_AUTHENTICATION_PACKET,
    AUTHENTIFIED_PACKET,
};

class Packet {
    public:
        enum PacketMode {TCP, UDP};

        class PacketBuildError : public std::exception {
            public:
                const char *what() const noexcept override {
                    return "Could not build Packet (?)";
                }
        };

        uint8_t getId() const {
            return (uint8_t) this->packetId;
        }

        Packet(int packetId) {
            this->packetId = packetId;
        }

        std::queue<uint8_t> &getData() {
            return this->data;
        }

        void setData(std::queue<uint8_t> &data) {
            this->data = data;
        }

        std::size_t getReadCursor() const {
            return this->readCursor;
        }

        void clearData() {
            while (!this->data.empty())
                data.pop();
            this->writeCursor = 0;
        }

        template<typename T>
        void write(T value) {
            ByteWriter<T, sizeof(T)> bw;

            bw.value = toNetwork(value);
            for (uint8_t c : bw.bytes) {
                this->data.push(c);
                writeCursor++;
            }
        }

        void write(const std::string &value) {
            this->write(static_cast<uint32_t>(value.size()));
            for (uint8_t c : value) {
                this->data.push(c);
                writeCursor++;
            }
        }

        // TODO : Verify
        template<typename T>
        T read(T &value) {
            ByteWriter<T, (std::size_t) sizeof(T)> bw;
            std::queue<uint8_t> data = this->getData();
            std::size_t index = 0;

            if (readCursor + sizeof(T) > (std::size_t) this->getData().size())
                throw PacketBuildError();
            while (index != readCursor) {
                data.pop();
                index++;
            }
            for (index = 0; index != sizeof(T); index++) {
                bw.bytes[index] = data.front();
                data.pop();
            }
            readCursor += sizeof(T);
            value = fromNetwork(bw.value);
            return value;
        }

        std::string read(std::string &value) {
            uint32_t stringLength = 0;
            uint8_t stringCharacter;

            this->read(stringLength);
            if (stringLength > MAX_STRING_SIZE)
                throw PacketBuildError();
            value.clear();
            for (std::size_t i = 0; i < stringLength; i++) {
                this->read(stringCharacter);
                value.push_back(stringCharacter);
            }
            return value;
        }

        int readInt(int i) {
            return this->read(i);
        }

        long readLong(long l) {
            return this->read(l);
        }

        char readChar(char c) {
            return this->read(c);
        }

        double readDouble(double d) {
            return this->read(d);
        }

        void writeInt(int i) {
            write(i);
        }

        void writeLong(long l) {
            write(l);
        }

        void writeChar(char c) {
            write(c);
        }

        void writeDouble(double d) {
            write(d);
        }

        virtual bool isEqual(const Packet &other) const
        {
            if (this->packetId != other.packetId) {
                return false;
            }
            return this->data == other.data;
        }

        virtual void serialize() = 0;
        virtual void unserialize() = 0;
        virtual const std::string getName() = 0;
        virtual std::shared_ptr<Packet> clone() const = 0;
        virtual enum PacketMode getMode() const = 0;
        virtual void display() = 0;
        virtual ~Packet() = default;
    private:
        int packetId;
        std::size_t writeCursor = 0;
        std::size_t readCursor = 0;
        std::queue<uint8_t> data;

        template<typename T>
        inline T toNetwork(T value) {
            if constexpr (sizeof(T) == 1) {
                return value;
            } else if constexpr (sizeof(T) == 2) {
                uint16_t temp;
                std::memcpy(&temp, &value, sizeof(T));
                temp = htons(temp);
                std::memcpy(&value, &temp, sizeof(T));
                return value;
            } else if constexpr (sizeof(T) == 4) {
                uint32_t temp;
                std::memcpy(&temp, &value, sizeof(T));
                temp = htonl(temp);
                std::memcpy(&value, &temp, sizeof(T));
                return value;
            } else if constexpr (sizeof(T) == 8) {
                uint64_t temp;
                std::memcpy(&temp, &value, sizeof(T));
                temp = __builtin_bswap64(temp);
                std::memcpy(&value, &temp, sizeof(T));
                return value;
            }
            return value;
        }

        template<typename T>
        inline T fromNetwork(T value) {
            return toNetwork(value);
        }
};

#endif /* !PACKET_HPP_ */
