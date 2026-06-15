#pragma once

#include "../types.h"
#include <iouring/core/Types.h>
#include <iouring/event/IoRing.h>
#include <iouring/net/Session.h>
#include <string>
#include <unordered_map>
#include <shared_mutex>
#include <memory>

class Room;

struct PlayerContext {
    iouring::core::SessionId session_id = 0;
    PlayerId player_id = 0;
    std::string username;
    CharId selected_char_id = 0;
    std::string char_name;
    int32_t level = 1;

    Room* room = nullptr;

    iouring::event::IoRing* worker_ring = nullptr;
    iouring::core::ContextId worker_id = 0;
    std::weak_ptr<iouring::net::Session> session;
};

class PlayerManager {
public:
    PlayerContext* Register(iouring::core::SessionId sid, PlayerId pid,
                            iouring::event::IoRing* ring,
                            iouring::core::ContextId worker_id,
                            std::weak_ptr<iouring::net::Session> sess);

    void Unregister(iouring::core::SessionId sid);

    PlayerContext* FindBySession(iouring::core::SessionId sid);
    PlayerContext* FindByPlayer(PlayerId pid);
    PlayerContext* FindByName(const std::string& name);

private:
    mutable std::shared_mutex mutex_;
    std::unordered_map<iouring::core::SessionId, std::unique_ptr<PlayerContext>> by_session_;
    std::unordered_map<PlayerId, PlayerContext*> by_player_;
    std::unordered_map<std::string, PlayerContext*> by_name_;
};
