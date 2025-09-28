#!/bin/bash
set -e

# -----------------------------
# Configuration
# -----------------------------
MULTICAST_ADDR=239.255.0.1
MULTICAST_PORT=12345

# -----------------------------
# Start CORBA multicast server
# -----------------------------
echo "=== Starting CORBA Naming Server ==="
./server/tao_multicast_server \
    -ORBListenEndpoints uiop://$MULTICAST_ADDR:$MULTICAST_PORT &
SERVER_PID=$!

# Wait a bit to ensure server is ready
sleep 2

# -----------------------------
# Start CORBA multicast clients
# -----------------------------
echo "=== Starting CORBA Naming Client ==="
for i in {1..3}; do
    ./client/tao_multicast_client \
        -ORBInitRef Hello=corbaloc:mcast:1.2@$MULTICAST_ADDR:$MULTICAST_PORT/Hello &
    sleep 1
done

wait $SERVER_PID