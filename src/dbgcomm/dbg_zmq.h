/******************************************************************************\
 * Copyright 2021 Hewlett Packard Enterprise Development LP.
 ******************************************************************************/
#pragma once

#include <mutex>
#include <condition_variable>
#include <queue>

#include "zmqnet.hpp"
#include "UnalignedFlatArrayMessageReader.hpp"
#include "capnp/message.h"
#include "capnp/serialize.h"

enum class ZMQNetStream : zmqnet::Stream::Id {
    BroadcastCommandStream,
    BroadcastEventStream,
    InternalCommandStream,
    FirstArbitraryStreamId
};

inline zmqnet::UnalignedFlatArrayMessageReader getReaderFromData(zmqnet::ByteArrayPtr data) {
    return zmqnet::UnalignedFlatArrayMessageReader(data);
}

// returns {command stream id, event stream id}
inline std::pair<zmqnet::Stream::Id, zmqnet::Stream::Id> generateStreamIdPair() {
    static auto nextId = static_cast<zmqnet::Stream::Id>(ZMQNetStream::FirstArbitraryStreamId);
    auto one = nextId++;
    auto two = nextId++;
    return {one, two};
}

inline zmqnet::Stream::Id commandStreamIdToEventStreamId(zmqnet::Stream::Id cmdId) {
    // this pattern holds even for the broadcast streams given that their order
    // in enum class ZMQNetStream doesn't change
    return ++cmdId;
}
