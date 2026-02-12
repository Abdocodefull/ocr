#ifndef PAGE_STREAMER_HPP
#define PAGE_STREAMER_HPP

#include <memory>
#include <string>
#include <vector>

// Forward declaration of cv::Mat to keep dependencies light for now
namespace cv {
class Mat;
}

namespace ocr {

/**
 * @brief Interface for page-by-page streaming of images.
 * This is key to keeping memory usage constant for large files.
 */
class PageStreamer {
public:
  virtual ~PageStreamer() = default;

  virtual bool hasNext() = 0;

  /**
   * @brief Fetches the next page.
   * Note: In a real implementation, this returns cv::Mat.
   * For the skeleton, we return a mock indicator.
   */
  virtual std::string next() = 0;

  virtual int totalPages() const = 0;
  virtual int currentIndex() const = 0;
};

/**
 * @brief Streams images from a folder.
 */
class ImageFolderStreamer : public PageStreamer {
public:
  ImageFolderStreamer(const std::string &folderPath);
  bool hasNext() override;
  std::string next() override;
  int totalPages() const override {
    return static_cast<int>(imageFiles.size());
  }
  int currentIndex() const override { return currentIdx; }

private:
  std::vector<std::string> imageFiles;
  int currentIdx = 0;
};

/**
 * @brief Streams pages from a PDF file.
 */
class PDFStreamer : public PageStreamer {
public:
  PDFStreamer(const std::string &pdfPath);
  bool hasNext() override;
  std::string next() override;
  int totalPages() const override { return totalCount; }
  int currentIndex() const override { return currentIdx; }

private:
  std::string path;
  int totalCount = 0; // Simulated
  int currentIdx = 0;
};

} // namespace ocr

#endif // PAGE_STREAMER_HPP
