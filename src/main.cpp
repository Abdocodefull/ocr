#include "ocr_engine.hpp"
#include <filesystem>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cout << "Usage: arabic_ocr <image_or_pdf_or_folder_path>" << std::endl;
    return 1;
  }

  std::string inputPath = argv[1];
  ocr::OCREngine engine;

  std::cout << "--- Arabic OCR Engine (Phase 2: Streaming) ---" << std::endl;

  if (fs::is_directory(inputPath)) {
    engine.processFolder(inputPath, "output_folder.html");
  } else if (inputPath.find(".pdf") != std::string::npos) {
    engine.processPDF(inputPath, "output.html");
  } else {
    engine.processImage(inputPath);
  }

  return 0;
}
