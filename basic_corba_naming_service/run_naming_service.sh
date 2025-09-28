#!/bin/bash
set -e

# -----------------------------
# Configuration
# -----------------------------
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
        -ORBListenEndpoints iiop://localhost:$NAMING_PORT &
    NAMING_PID=$!
    sleep 2
fi

# Wait a bit to ensure Naming Service is ready
sleep 2

# -----------------------------
# Start CORBA server
# -----------------------------
echo "=== Starting CORBA Naming Server ==="
./server/corba_naming_server \
    -ORBInitRef NameService=corbaloc:iiop:localhost:$NAMING_PORT &
SERVER_PID=$!

# Wait a bit to ensure server is ready
sleep 2

# -----------------------------
# Start CORBA client
# -----------------------------
echo "=== Starting CORBA Naming Client ==="
./client/corba_naming_client \
    -ORBInitRef NameService=corbaloc:iiop:localhost:$NAMING_PORT
