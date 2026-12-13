#include "../include/fault_manager.h"
#include <algorithm>

FaultManager::FaultManager(uint32_t self_id)
    : self_id_(self_id) {}

void FaultManager::handle_peer_failure(
    uint32_t failed_peer_id,
    const std::unordered_set<uint32_t>& currently_active_peer_ids,
    FileManager& file_mgr,
    ChatManager& chat_mgr,
    DownloadManager& download_mgr
) {
    if (failed_peer_id == 0 || failed_peer_id == self_id_) {
        return;
    }

    failed_peers_.insert(failed_peer_id);
    chat_mgr.drop_pending_for_peer(failed_peer_id);
    download_mgr.handle_timeouts_and_peer_loss(currently_active_peer_ids);
    file_mgr.prune_peer_from_replicas(failed_peer_id);
}

std::vector<uint32_t> FaultManager::get_backup_sources(
    uint32_t file_id,
    uint32_t chunk_index,
    const FileManager& file_mgr,
    const std::unordered_set<uint32_t>& active_peer_ids
) const {
    std::vector<uint32_t> sources;
    uint64_t ckey = FileManager::make_chunk_key(file_id, chunk_index);
    const auto& chunks = file_mgr.get_chunks();
    auto it = chunks.find(ckey);
    if (it == chunks.end()) {
        return sources;
    }

    for (uint32_t pid : it->second.replica_peer_ids) {
        if (pid == self_id_ || active_peer_ids.find(pid) != active_peer_ids.end()) {
            sources.push_back(pid);
        }
    }
    return sources;
}

std::vector<ReplicationTask> FaultManager::plan_re_replication(
    FileManager& file_mgr,
    const std::vector<uint32_t>& active_peer_ids,
    size_t min_replicas
) {
    std::vector<ReplicationTask> tasks;
    if (active_peer_ids.empty()) {
        return tasks;
    }

    std::unordered_set<uint32_t> active_set(active_peer_ids.begin(), active_peer_ids.end());
    active_set.insert(self_id_);
    file_mgr.retain_only_active_replicas(active_set);

    for (const auto& kv : file_mgr.get_chunks()) {
        const ChunkMeta& cmeta = kv.second;
        size_t desired = std::min(min_replicas, active_set.size());
        if (cmeta.replica_peer_ids.size() >= desired || cmeta.replica_peer_ids.empty()) {
            continue;
        }

        uint32_t surviving_source = cmeta.replica_peer_ids.front();
        for (size_t i = 0; i < active_peer_ids.size(); ++i) {
            uint32_t candidate = active_peer_ids[(rr_target_cursor_ + i) % active_peer_ids.size()];
            if (candidate == surviving_source) continue;
            if (std::find(cmeta.replica_peer_ids.begin(), cmeta.replica_peer_ids.end(), candidate) ==
                cmeta.replica_peer_ids.end()) {
                ReplicationTask t;
                t.file_id = cmeta.file_id;
                t.chunk_index = cmeta.chunk_index;
                t.source_peer_id = surviving_source;
                t.target_peer_id = candidate;
                tasks.push_back(t);
                rr_target_cursor_ = (rr_target_cursor_ + i + 1) % active_peer_ids.size();
                break;
            }
        }
    }
    return tasks;
}

bool FaultManager::is_file_recoverable(
    uint32_t file_id,
    const FileManager& file_mgr,
    const std::unordered_set<uint32_t>& active_peer_ids
) const {
    const auto& files = file_mgr.get_files();
    auto fit = files.find(file_id);
    if (fit == files.end() || fit->second.total_chunks == 0) {
        return false;
    }

    for (uint32_t c = 0; c < fit->second.total_chunks; ++c) {
        std::vector<uint8_t> local_buf;
        if (file_mgr.read_chunk_bytes(file_id, c, local_buf) && !local_buf.empty()) {
            continue;
        }
        if (get_backup_sources(file_id, c, file_mgr, active_peer_ids).empty()) {
            return false;
        }
    }
    return true;
}

const std::unordered_set<uint32_t>& FaultManager::get_failed_peers() const {
    return failed_peers_;
}
