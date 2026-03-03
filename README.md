# Smart Face Recognition Attendance System with DeepSeek AI

A C++-based smart attendance system that integrates Baidu Face Recognition API and DeepSeek LLM for real-time face detection, identity verification, and automated attendance report generation.

## Features

- **Real-time Face Detection** - OpenCV-powered camera capture with Haar cascade classifier
- **Image Preprocessing** - Grayscale conversion and histogram equalization for improved accuracy (95%+)
- **Face Search & Matching** - Baidu Face API integration with configurable similarity threshold (>80%)
- **Automated Logging** - Automatic timestamp and user ID recording upon successful recognition
- **AI-Powered Reports** - DeepSeek LLM generates intelligent attendance analysis reports

## Tech Stack

- **Language**: C++11+
- **Image Processing**: OpenCV
- **Face Recognition**: Baidu Smart Cloud Face API
- **LLM**: DeepSeek API
- **HTTP Client**: libcurl
- **JSON**: jsoncpp

## Project Structure

```
├── main.cpp               # Face recognition attendance main program
├── deepseek_AA.cpp        # DeepSeek AI report generator
├── config.h.example       # Configuration template
├── face.h                 # Baidu Face API wrapper
├── base/                  # Baidu SDK base utilities
│   ├── base.h
│   ├── base64.h
│   ├── http.h
│   └── utils.h
└── ...                    # Other Baidu API headers
```

## Prerequisites

- C++11 or higher
- OpenCV (with Haar cascades)
- libcurl (with SSL support)
- openssl
- jsoncpp (>=1.6.2)

## Installation

### 1. Install Dependencies

**Ubuntu/Debian:**
```bash
sudo apt-get install libopencv-dev libcurl4-openssl-dev libssl-dev libjsoncpp-dev
```

**macOS:**
```bash
brew install opencv curl openssl jsoncpp
```

### 2. Clone the Repository

```bash
git clone https://github.com/YukiNes/Smart-Face-Recognition-Attendance-System.git
cd Smart-Face-Recognition-Attendance-System
```

### 3. Configure API Keys

1. Copy the example config file:
```bash
cp config.h.example config.h
```

2. Edit `config.h` with your API keys:
```cpp
namespace BaiduConfig {
    const std::string APP_ID = "YOUR_BAIDU_APP_ID";
    const std::string API_KEY = "YOUR_BAIDU_API_KEY";
    const std::string SECRET_KEY = "YOUR_BAIDU_SECRET_KEY";
}

namespace DeepSeekConfig {
    const std::string API_KEY = "YOUR_DEEPSEEK_API_KEY";
}
```

Get your API keys from:
- [Baidu Smart Cloud](https://cloud.baidu.com/)
- [DeepSeek Platform](https://platform.deepseek.com/)

### 4. Compile

```bash
g++ -std=c++11 main.cpp -o main `pkg-config --cflags --libs opencv4` -lcurl -lcrypto -ljsoncpp
g++ -std=c++11 deepseek_AA.cpp -o deepseek_AA -lcurl -ljsoncpp
```

## Usage

### 1. Register Faces

Upload face images to your Baidu Face Database via the Baidu Smart Cloud console.

### 2. Run Attendance System

```bash
./main
```

The system will:
1. Open the camera
2. Detect faces in real-time
3. Match faces against the database
4. Display user ID and timestamp when recognized (score > 80)

### 3. Generate AI Report

```bash
./deepseek_AA attendance.csv "Generate an attendance summary report"
```

## License

MIT License

## Acknowledgments

- [Baidu AI Open Platform](https://ai.baidu.com/)
- [DeepSeek](https://www.deepseek.com/)
- [OpenCV](https://opencv.org/)
