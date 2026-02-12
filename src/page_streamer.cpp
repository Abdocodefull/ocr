#include "page_streamer.hpp"
#include <algorithm>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace ocr {

namespace fs = std::filesystem;

// --- ImageFolderStreamer ---

ImageFolderStreamer::ImageFolderStreamer(const std::string &folderPath) {
  if (!fs::exists(folderPath) || !fs::is_directory(folderPath)) {
    std::cerr << "[ImageFolderStreamer] Error: Path is not a directory: "
              << folderPath << std::endl;
    return;
  }

  for (const auto &entry : fs::directory_iterator(folderPath)) {
    if (entry.is_regular_file()) {
      std::string ext = entry.path().extension().string();
      std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
      if (ext == ".jpg" || ext == ".png" || ext == ".tiff" || ext == ".bmp") {
        imageFiles.push_back(entry.path().string());
      }
    }
  }
  std::sort(imageFiles.begin(), imageFiles.end());
}

bool ImageFolderStreamer::hasNext() {
  return currentIdx < static_cast<int>(imageFiles.size());
}

std::string ImageFolderStreamer::next() {
  if (!hasNext())
    return "";
  return imageFiles[currentIdx++];
}

// --- PDFStreamer ---

PDFStreamer::PDFStreamer(const std::string &pdfPath) : path(pdfPath) {
  std::cout << "[PDFStreamer] Opening PDF: " << pdfPath << std::endl;
  totalCount = 10; // Mock count
}

bool PDFStreamer::hasNext() { return currentIdx < totalCount; }

std::string PDFStreamer::next() {
  if (!hasNext())
    return "";
  return "PDF_Page_" + std::to_string(++currentIdx);
}

} // namespace ocr
