#pragma once

#include <iouring/game/Room.h>

class DungeonRoom final : public iouring::game::Room {
public:
    using Room::Room;

protected:
    void OnPacket(iouring::game::PlayerState& player,
                  iouring::game::PacketId packet_id,
                  std::span<const std::byte> payload) override;
};
