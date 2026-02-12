#ifndef OCR_ENGINE_HPP
#define OCR_ENGINE_HPP

#include <memory>
#include <string>
#include <vector>

namespace ocr {

struct BBox {
  int x, y, width, height;
};

struct DetectionResult {
  std::string type; // paragraph, title, table, etc.
  BBox bbox;
  std::string text;
  float confidence;
};

class OCREngine {
public:
  OCREngine();
  ~OCREngine();

  bool initialize(const std::string &layoutModelPath,
                  const std::string &ocrModelPath);

  // Process a single image path
  std::vector<DetectionResult> processImage(const std::string &imagePath);

  // Placeholder for folder/page streaming
  void processPDF(const std::string &pdfPath, const std::string &outputPath);
  void processFolder(const std::string &folderPath,
                     const std::string &outputPath);

private:
  struct Impl;
  std::unique_ptr<Impl> pImpl;
};

} // namespace ocr

#endif // OCR_ENGINE_HPP
