#include "ocr_engine.hpp"
#include "page_streamer.hpp"
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace ocr {

struct OCREngine::Impl {
  // OpenCV and ONNX Runtime members will go here
};

OCREngine::OCREngine() : pImpl(std::make_unique<Impl>()) {}
OCREngine::~OCREngine() = default;

bool OCREngine::initialize(const std::string &layoutModelPath,
                           const std::string &ocrModelPath) {
  std::cout << "[OCREngine] Initializing with models: " << std::endl;
  std::cout << "  - Layout: " << layoutModelPath << std::endl;
  std::cout << "  - OCR: " << ocrModelPath << std::endl;
  return true; // Placeholder
}

std::vector<DetectionResult>
OCREngine::processImage(const std::string &imagePath) {
  std::cout << "[OCREngine] Processing image: " << imagePath << std::endl;
  return {}; // Placeholder
}

void OCREngine::processPDF(const std::string &pdfPath,
                           const std::string &outputPath) {
  std::cout << "[OCREngine] Processing PDF (Streaming): " << pdfPath << " -> "
            << outputPath << std::endl;

  PDFStreamer streamer(pdfPath);
  while (streamer.hasNext()) {
    std::string page = streamer.next();
    std::cout << "[OCREngine]   --> Processing page " << streamer.currentIndex()
              << "/" << streamer.totalPages() << ": " << page << std::endl;
  }
  std::cout << "[OCREngine] Done processing all pages." << std::endl;
}

void OCREngine::processFolder(const std::string &folderPath,
                              const std::string &outputPath) {
  std::cout << "[OCREngine] Processing Folder (Streaming): " << folderPath
            << " -> " << outputPath << std::endl;

  ImageFolderStreamer streamer(folderPath);
  if (streamer.totalPages() == 0) {
    std::cout << "  [Warning] No images found in folder." << std::endl;
    return;
  }

  while (streamer.hasNext()) {
    std::string imagePath = streamer.next();
    std::cout << "[OCREngine]   --> Processing image "
              << streamer.currentIndex() << "/" << streamer.totalPages() << ": "
              << imagePath << std::endl;
  }
  std::cout << "[OCREngine] Done processing folder." << std::endl;
}

} // namespace ocr
