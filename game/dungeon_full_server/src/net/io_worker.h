#pragma once

#include "outbound_mailbox.h"

#include <iouring/event/IoRing.h>
#include <iouring/core/SendBuffer.h>
#include <iouring/net/Listener.h>
#include <iouring/net/Session.h>
#include <iouring/event/JobQueue.h>
#include <iouring/event/JobTimer.h>
#include <iouring/event/GlobalQueue.h>
#include <iouring/core/Types.h>
#include <thread>
#include <atomic>
#include <unordered_map>

class IoWorker {
public:
    IoWorker(iouring::core::ContextId id,
             iouring::event::GlobalQueue& global_queue,
             iouring::event::JobTimer& timer);

    void Start(const iouring::core::Address& addr,
               iouring::net::SessionFactory factory);
    void Stop();

    iouring::core::ContextId             Id()   const { return id_; }
    iouring::event::IoRing*         Ring()       { return ring_.get(); }
    iouring::core::buffer::BufferPool&   Pool()       { return pool_; }

    void EnqueueOutbound(OutboundMessage msg);
    void AddSession(iouring::core::SessionId sid, iouring::net::SessionRef session);
    void RemoveSession(iouring::core::SessionId sid);
    iouring::net::Session* FindSession(iouring::core::SessionId sid);

private:
    void Run();
    void Wake();
    void DrainOutbox();

    iouring::core::ContextId id_;
    std::unique_ptr<iouring::event::IoRing> ring_;
    iouring::core::buffer::BufferPool pool_;
    std::shared_ptr<iouring::net::Listener> listener_;
    std::thread thread_;
    std::atomic<bool> running_{false};

    std::unordered_map<iouring::core::SessionId, iouring::net::SessionRef> sessions_;
    WorkerOutbox outbox_;

    iouring::event::GlobalQueue& global_queue_;
    iouring::event::JobTimer& timer_;
};
