#!/bin/bash

# Management script for drogon-jwt-test
# Usage: ./manage.sh [build|run|stop|test|clean]

set -e

PROJECT_NAME="drogon-jwt-test"
BUILD_DIR="build"
SERVER_PID_FILE="$BUILD_DIR/server.pid"

function show_help() {
    echo "Usage: $0 [command]"
    echo ""
    echo "Commands:"
    echo "  build    Build the project"
    echo "  run      Start the server in background"
    echo "  stop     Stop the running server"
    echo "  test     Run unit tests"
    echo "  clean    Clean build directory"
    echo "  help     Show this help"
    echo ""
    echo "Examples:"
    echo "  $0 build"
    echo "  $0 run"
    echo "  $0 test"
    echo "  $0 stop"
}

function build_project() {
    echo "Building $PROJECT_NAME..."

    if [ ! -d "$BUILD_DIR" ]; then
        mkdir -p "$BUILD_DIR"
        cd "$BUILD_DIR"
        cmake ..
        cd ..
    fi

    cd "$BUILD_DIR"
    make

    if [ $? -eq 0 ]; then
        echo "Build successful!"
    else
        echo "Build failed!"
        exit 1
    fi
}

function run_server() {
    echo "Starting $PROJECT_NAME server..."

    if [ ! -f "$BUILD_DIR/$PROJECT_NAME" ]; then
        echo "Executable not found. Please build first with: $0 build"
        exit 1
    fi

    cd "$BUILD_DIR"
    ./$PROJECT_NAME &

    echo "Server started. PID: $!"
    echo $! > server.pid
}

function stop_server() {
    if [ -f "$SERVER_PID_FILE" ]; then
        PID=$(cat "$SERVER_PID_FILE")
        echo "Stopping server with PID: $PID"
        kill $PID 2>/dev/null || true
        rm "$SERVER_PID_FILE"
        echo "Server stopped."
    else
        echo "No server PID file found. Trying to kill any $PROJECT_NAME process..."
        pkill -f "$PROJECT_NAME" || true
    fi
}

function run_tests() {
    echo "Running tests..."

    if [ ! -d "$BUILD_DIR" ]; then
        echo "Build directory not found. Please build first with: $0 build"
        exit 1
    fi

    cd "$BUILD_DIR"
    make test

    if [ $? -eq 0 ]; then
        echo "Tests passed!"
    else
        echo "Tests failed!"
        exit 1
    fi
}

function clean_build() {
    echo "Cleaning build directory..."
    rm -rf "$BUILD_DIR"
    echo "Clean complete."
}

case "$1" in
    build)
        build_project
        ;;
    run)
        run_server
        ;;
    stop)
        stop_server
        ;;
    test)
        run_tests
        ;;
    clean)
        clean_build
        ;;
    help|--help|-h)
        show_help
        ;;
    *)
        echo "Invalid command: $1"
        echo ""
        show_help
        exit 1
        ;;
esac