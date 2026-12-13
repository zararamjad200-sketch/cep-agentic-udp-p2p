#include <iostream>
#include <string>
#include <cstdint>
#include <unistd.h>
#include "../include/socket_utils.h"
#include "../include/protocol.h"
#include "../include/peer_manager.h"
#include "../include/chat_manager.h"
#include "../include/file_manager.h"
#include "../include/download_manager.h"
#include "../include/fault_manager.h"
#include "../include/p2p_engine.h"

int main(int argc, char* argv[]) {
    int peer_id = -1;
    int port = -1;
    std::string data_dir;
    std::string bootstrap_ip;
    int bootstrap_port = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--id" && i + 1 < argc) {
            peer_id = std::stoi(argv[++i]);
        } else if (arg == "--port" && i + 1 < argc) {
            port = std::stoi(argv[++i]);
        } else if (arg == "--dir" && i + 1 < argc) {
            data_dir = argv[++i];
        } else if (arg == "--peer-ip" && i + 1 < argc) {
            bootstrap_ip = argv[++i];
        } else if (arg == "--peer-port" && i + 1 < argc) {
            bootstrap_port = std::stoi(argv[++i]);
        }
    }

    if (peer_id <= 0 || port <= 0 || port > 65535 || data_dir.empty()) {
        std::cerr << "Usage: peer --id <id> --port <port> --dir <dir> [--peer-ip <ip> --peer-port <port>]\n";
        return 1;
    }

    int udp_sock = create_and_bind_udp_socket(port);
    if (udp_sock < 0 || !set_non_blocking(udp_sock)) {
        std::cerr << "Failed to initialize non-blocking UDP socket on port " << port << "\n";
        if (udp_sock >= 0) {
            close(udp_sock);
        }
        return 1;
    }

    PeerManager peer_mgr(static_cast<uint32_t>(peer_id), 6);
    ChatManager chat_mgr(static_cast<uint32_t>(peer_id), 500, 5);
    FileManager file_mgr(static_cast<uint32_t>(peer_id), data_dir, DEFAULT_CHUNK_SIZE);
    DownloadManager download_mgr(static_cast<uint32_t>(peer_id), data_dir, 800, 5);
    FaultManager fault_mgr(static_cast<uint32_t>(peer_id));
    EngineConfig cfg;
    cfg.self_id = static_cast<uint32_t>(peer_id);
    cfg.bind_ip = "127.0.0.1";
    cfg.port = static_cast<uint16_t>(port);
    cfg.data_dir = data_dir;
    cfg.bootstrap_ip = bootstrap_ip;
    cfg.bootstrap_port = static_cast<uint16_t>(bootstrap_port);

    P2PEngine engine(cfg, udp_sock, peer_mgr, chat_mgr, file_mgr, download_mgr, fault_mgr);
    engine.run();

    close(udp_sock);
    return 0;
}