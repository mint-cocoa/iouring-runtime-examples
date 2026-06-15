#pragma once

#include <iouring/stream/AcmeHttpChallengeServer.h>
#include <iouring/stream/TcpProxyServer.h>

namespace iouring::examples::tcp_reverse_proxy {

namespace proxy = iouring::stream;

struct AppConfig {
    proxy::TcpProxyConfig stream;
    proxy::AcmeHttpChallengeConfig acme_http;
};

void ConfigureLoggingFromEnv();

AppConfig LoadConfigFromEnv();

} // namespace iouring::examples::tcp_reverse_proxy
