# RéseauType

[![Build](https://github.com/KaitoMomota/ReseauType/actions/workflows/build.yml/badge.svg)](https://github.com/KaitoMomota/ReseauType/actions/workflows/build.yml)

RéseauType is the library that connects the players of a game to its server.

In a multiplayer game, each player has the game open on their own computer, and they all
connect to one server. When a player shoots, their game sends "I shot" to the server. The
server then tells every other player "this player shot", so everyone sees the same thing.

RéseauType handles all of these messages: it sends them, receives them, and runs the
right code when one arrives.

I wrote it for [R-Type](https://github.com/ManiGillier/rtype), a multiplayer bullet hell we made
as a team. Instead of using an existing library like Asio, we wanted our own, so here it is,
pulled out of the game with its history.

```
  Player 1 ──┐
             │       messages (packets)
  Player 2 ──┼─────────────────────────────▶  Server
             │  ◀─────────────────────────────  (one game,
  Player 3 ──┘                                   every player)
```

## Packets, TCP and UDP

Each message is a packet, a small C++ class that says what it contains. The library turns it
into bytes, compresses it with zlib and sends it. The other side rebuilds the same packet and
runs the handler you registered for it, called an executor.

Every player is connected twice. TCP for what must arrive (logging in, joining a lobby),
UDP for what must arrive fast (positions, many times per second, where losing one is fine).
The server ties both connections to the same player with a small handshake when they join.

Everything is non-blocking and goes through a single `poll()` with no timeout, so nothing
spins for nothing. When another thread wants to send a packet, it wakes `poll()` up.

```
 Client                                  Server
 packet ─▶ serialize ─▶ compress ─▶ TCP/UDP ─▶ decompress ─▶ unserialize ─▶ executor
```

It's C++20 and Linux only.

## Build

```sh
cmake -S . -B build
cmake --build build
```

You need zlib. The build also gives you the echo example and `rcon` (see below). Turn them off with
`-DRESEAUTYPE_BUILD_EXAMPLES=OFF` and `-DRESEAUTYPE_BUILD_RCON=OFF`.

## Example

```sh
./build/examples/echo_server 4242
./build/examples/echo_client 127.0.0.1 4242 "Hello"
```

A packet looks like this:

```cpp
class MessagePacket : public Packet {
    public:
        MessagePacket(std::string message="") :
            Packet(PacketId::USER_PACKET), message(message) {}

        enum PacketMode getMode() const { return PacketMode::TCP; }
        void serialize() { this->write(message); }
        void unserialize() { this->read(message); }
        ...
};
```

You register it, then add an executor to run code when it arrives:

```cpp
PacketManager::getInstance().registerPacket(std::make_shared<MessagePacket>());
server.getPacketListener().addExecutor(std::make_unique<EchoExecutor>());
```

The rest is in [examples/echo](examples/echo) and the [documentation](docs/README.md).

## RCON

`rcon` is a small console to manage a server remotely: list the connected players, kick or
ban someone... It sends its commands with a key, and the server only answers if the key matches.

In R-Type the server handled every command. Here, the echo server supports `list` and `kick`,
if you start it with a key:

```sh
./build/examples/echo_server 4242 mykey
cp rcon/rcon.cfg.example rcon.cfg        # then set RCON_KEY=mykey
./build/rcon/rcon 127.0.0.1 4242
```

`rcon` reads `rcon.cfg` from the folder you run it in. Type `help` to see the commands.

## Team

I wrote most of the library and the RCON client. Thanks to
[ManiGillier](https://github.com/ManiGillier), [hugopoggetti](https://github.com/hugopoggetti)
and [Boo-cher](https://github.com/Boo-cher), who worked on the game around it and helped on
the library. The game packets were removed from this repo, the whole game is on
[Mani's repo](https://github.com/ManiGillier/rtype).
