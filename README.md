# OpenRouter C++ Chatbot

A simple C++ chatbot that uses OpenRouter (default model: `google/gemini-1.5-flash`).

## Prerequisites

1. **Get OpenRouter API Key**: 
   - Visit https://openrouter.ai/
   - Sign in and create an API key

2. **Install Dependencies**:
   
   ### On Windows (using vcpkg):
   ```
   vcpkg install curl:x64-windows jsoncpp:x64-windows
   ```

   ### On Linux (Ubuntu/Debian):
   ```
   sudo apt-get install libcurl4-openssl-dev libjsoncpp-dev cmake build-essential
   ```

   ### On macOS:
   ```
   brew install curl jsoncpp cmake
   ```

## Compilation

### Using CMake:
```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### On Windows (with MSVC):
```bash
mkdir build
cd build
cmake -G "Visual Studio 17 2022" ..
cmake --build . --config Release
```

## Running the Chatbot

CLI build/run remains the same; the binary now uses embedded defaults but still respects `OPENROUTER_API_KEY` and `OPENROUTER_MODEL` if set before launch.

## Features

- Real-time chat through OpenRouter
- Maintains conversation state for better replies
- Default model `google/gemini-2.0-flash-001` with ability to override via env vars
- JSON-based API communication

## Notes

- Keep your API key secure and never commit it to version control
- Set `OPENROUTER_API_KEY` (and optionally `OPENROUTER_MODEL`) before launching if you want to override the built-in defaults
- Internet connection is required for API calls

## Web UI (Gemini Chatboard)

1. Open `ui/index.html` in a browser (use a local static server for best results).
2. The UI comes with a bold neon-glass aesthetic, orbit gradients, animated bubbles, and desktop/mobile layouts.
3. Requests go directly to OpenRouter using the same default key/model; edit `ui/app.js` if you want to change them or read from environment variables served via backend.
