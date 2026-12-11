#include <lantern/types.h>
#include <string>
#include <fstream>
#include <torch/torch.h>
// All standard torchvision ops use the ATen dispatcher (torchvision 0.29+ uses
// stable ABI internally; dispatcher accepts torch::Tensor and handles conversion).
#include <torchvisionlib/torchvisionlib.h>
#include <torchvisionlib/torchvisionlib_types.h>
#include "ops/ms_deform_attn/ms_deform_attn.h"

namespace {
static auto& nms_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::nms", "");
  return op;
}
static auto& roi_align_rotated_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::roi_align_rotated", "");
  return op;
}
static auto& box_iou_rotated_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::box_iou_rotated", "");
  return op;
}
static auto& deform_conv2d_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::deform_conv2d", "");
  return op;
}
static auto& ps_roi_align_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::ps_roi_align", "");
  return op;
}
static auto& ps_roi_pool_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::ps_roi_pool", "");
  return op;
}
static auto& roi_align_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::roi_align", "");
  return op;
}
static auto& roi_pool_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("torchvision::roi_pool", "");
  return op;
}
} // anonymous namespace

// [[torch::export]]
torch::Tensor vision_ops_nms(torch::Tensor dets, torch::Tensor scores, double iou_threshold) {
  return nms_op()
    .typed<torch::Tensor(torch::Tensor, torch::Tensor, double)>()
    .call(dets, scores, iou_threshold);
}

// [[torch::export]]
torch::Tensor vision_ops_ms_deform_attn(
    torch::Tensor value,
    torch::Tensor spatial_shapes,
    torch::Tensor level_start_index,
    torch::Tensor sampling_loc,
    torch::Tensor attn_weight,
    std::int64_t im2col_step) {
  return vision::ops::ms_deform_attn(
    value,
    spatial_shapes,
    level_start_index,
    sampling_loc,
    attn_weight,
    im2col_step
  );
}

// [[torch::export]]
torch::Tensor vision_ops_roi_align_rotated(
    torch::Tensor input,
    torch::Tensor rois,
    std::int64_t pooled_height,
    std::int64_t pooled_width,
    double spatial_scale,
    std::int64_t sampling_ratio,
    bool aligned,
    bool clockwise) {
  return roi_align_rotated_op()
    .typed<torch::Tensor(torch::Tensor, torch::Tensor, double, c10::SymInt, c10::SymInt, int64_t, bool, bool)>()
    .call(input, rois, spatial_scale, pooled_height, pooled_width, sampling_ratio, aligned, clockwise);
}

// [[torch::export]]
torch::Tensor vision_ops_box_iou_rotated(torch::Tensor boxes1, torch::Tensor boxes2) {
  return box_iou_rotated_op()
    .typed<torch::Tensor(torch::Tensor, torch::Tensor)>()
    .call(boxes1, boxes2);
}

// [[torch::export]]
torch::Tensor vision_ops_deform_conv2d(
    torch::Tensor input,
    torch::Tensor weight,
    torch::Tensor offset,
    torch::Tensor mask,
    torch::Tensor bias,
    std::int64_t stride_h,
    std::int64_t stride_w,
    std::int64_t pad_h,
    std::int64_t pad_w,
    std::int64_t dilation_h,
    std::int64_t dilation_w,
    std::int64_t groups,
    std::int64_t offset_groups,
    bool use_mask) {
  return deform_conv2d_op()
    .typed<torch::Tensor(torch::Tensor, torch::Tensor, torch::Tensor, torch::Tensor, torch::Tensor,
                         c10::SymInt, c10::SymInt, c10::SymInt, c10::SymInt,
                         c10::SymInt, c10::SymInt, c10::SymInt, c10::SymInt, bool)>()
    .call(input, weight, offset, mask, bias,
          stride_h, stride_w, pad_h, pad_w,
          dilation_h, dilation_w, groups, offset_groups, use_mask);
}

// [[torch::export(register_types=c("tensor_pair", "TensorPair", "void*", "torchvisionlib::tensor_pair"))]]
tensor_pair vision_ops_ps_roi_align(
    torch::Tensor input,
    torch::Tensor rois,
    double spatial_scale,
    int64_t pooled_height,
    int64_t pooled_width,
    int64_t sampling_ratio) {
  return ps_roi_align_op()
    .typed<tensor_pair(torch::Tensor, torch::Tensor, double, c10::SymInt, c10::SymInt, int64_t)>()
    .call(input, rois, spatial_scale, pooled_height, pooled_width, sampling_ratio);
};

// [[torch::export]]
tensor_pair vision_ops_ps_roi_pool(
    torch::Tensor input,
    torch::Tensor rois,
    double spatial_scale,
    int64_t pooled_height,
    int64_t pooled_width) {
  return ps_roi_pool_op()
    .typed<tensor_pair(torch::Tensor, torch::Tensor, double, c10::SymInt, c10::SymInt)>()
    .call(input, rois, spatial_scale, pooled_height, pooled_width);
}

// [[torch::export]]
torch::Tensor vision_ops_roi_align(
    torch::Tensor input,
    torch::Tensor rois,
    double spatial_scale,
    int64_t pooled_height,
    int64_t pooled_width,
    int64_t sampling_ratio,
    bool aligned) {
  return roi_align_op()
    .typed<torch::Tensor(torch::Tensor, torch::Tensor, double, c10::SymInt, c10::SymInt, int64_t, bool)>()
    .call(input, rois, spatial_scale, pooled_height, pooled_width, sampling_ratio, aligned);
}

// [[torch::export]]
tensor_pair vision_ops_roi_pool(
    torch::Tensor input,
    torch::Tensor rois,
    double spatial_scale,
    int64_t pooled_height,
    int64_t pooled_width) {
  return roi_pool_op()
    .typed<tensor_pair(torch::Tensor, torch::Tensor, double, c10::SymInt, c10::SymInt)>()
    .call(input, rois, spatial_scale, pooled_height, pooled_width);
}

namespace {
static torch::Tensor read_file_to_tensor(const std::string& fpath) {
  std::ifstream file(fpath, std::ios::binary | std::ios::ate);
  if (!file) throw std::runtime_error("Cannot open file: " + fpath);
  std::streamsize size = file.tellg();
  file.seekg(0, std::ios::beg);
  std::vector<char> buffer(size);
  if (!file.read(buffer.data(), size))
    throw std::runtime_error("Error reading file: " + fpath);
  return torch::from_blob(buffer.data(), {size}, torch::kByte).clone();
}

static auto& decode_jpeg_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("image::decode_jpeg", "");
  return op;
}
static auto& decode_png_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("image::decode_png", "");
  return op;
}
static auto& decode_image_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("image::decode_image", "");
  return op;
}
static auto& encode_jpeg_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("image::encode_jpeg", "");
  return op;
}
static auto& encode_png_op() {
  static auto op = torch::Dispatcher::singleton()
    .findSchemaOrThrow("image::encode_png", "");
  return op;
}
} // namespace

// [[torch::export]]
torch::Tensor vision_read_jpeg(std::string fpath) {
  auto data = read_file_to_tensor(fpath);
  return decode_jpeg_op()
    .typed<torch::Tensor(torch::Tensor, int64_t, bool)>()
    .call(data, 0LL, false);
}

// [[torch::export]]
torch::Tensor vision_read_jpeg_float(std::string fpath) {
  return vision_read_jpeg(fpath).to(torch::kFloat32).div_(255);
}

// [[torch::export]]
torch::Tensor vision_read_png(std::string fpath, int64_t mode = 0) {
  auto data = read_file_to_tensor(fpath);
  auto img = decode_png_op()
    .typed<torch::Tensor(torch::Tensor, int64_t, bool)>()
    .call(data, mode, false);
  return img.to(torch::kFloat32).div_(255);
}

// [[torch::export]]
torch::Tensor vision_read_image(std::string fpath, int64_t mode = 0) {
  auto data = read_file_to_tensor(fpath);
  auto img = decode_image_op()
    .typed<torch::Tensor(torch::Tensor, int64_t, bool)>()
    .call(data, mode, false);
  return img.to(torch::kFloat32).div_(255);
}

// [[torch::export]]
torch::Tensor vision_encode_jpeg(torch::Tensor data, int64_t quality) {
  return encode_jpeg_op()
    .typed<torch::Tensor(torch::Tensor, int64_t)>()
    .call(data, quality);
}

// [[torch::export]]
torch::Tensor vision_encode_png(torch::Tensor data, int64_t compression_level) {
  return encode_png_op()
    .typed<torch::Tensor(torch::Tensor, int64_t)>()
    .call(data, compression_level);
}
