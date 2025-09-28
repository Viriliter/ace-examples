#!/bin/bash
set -e

# -----------------------------
# Configuration
# -----------------------------
NAMING_ADDR=239.255.0.1
NAMING_PORT=12345

# -----------------------------
# Start TAO Naming Service
# -----------------------------
if pgrep -f "Naming_Service.*$NAMING_PORT" >/dev/null; then
    echo "=== TAO Naming Service is already running on port $NAMING_PORT ==="
    NAMING_PID=""
else
    echo "=== Starting TAO Naming Service on port $NAMING_PORT ==="
    $TAO_ROOT/orbsvcs/Naming_Service/tao_cosnaming \
        -ORBListenEndpoints iiop://$NAMING_ADDR:$NAMING_PORT \
        -mcast $NAMING_ADDR:$NAMING_PORT &
    NAMING_PID=$!
    sleep 2
fi

# Wait a bit to ensure Naming Service is ready
sleep 2

# -----------------------------
# Start CORBA server
# -----------------------------
echo "=== Starting CORBA Naming Server ==="
./server/tao_multicast_server \
    -ORBListenEndpoints uiop://$NAMING_ADDR:$NAMING_PORT &
SERVER_PID=$!

# Wait a bit to ensure server is ready
sleep 2

# -----------------------------
# Start CORBA clients
# -----------------------------
echo "=== Starting CORBA Naming Client ==="
./client/tao_multicast_client \
    -ORBInitRef NameService=corbaloc:uiop:1.2@$NAMING_ADDR:$NAMING_PORT/NameService &
sleep 1
./client/tao_multicast_client \
    -ORBInitRef NameService=corbaloc:uiop:1.2@$NAMING_ADDR:$NAMING_PORT/NameService &
sleep 1
./client/tao_multicast_client \
    -ORBInitRef NameService=corbaloc:uiop:1.2@$NAMING_ADDR:$NAMING_PORT/NameService &
sleep 1
./client/tao_multicast_client \
    -ORBInitRef NameService=corbaloc:uiop:1.2@$NAMING_ADDR:$NAMING_PORT/NameService
