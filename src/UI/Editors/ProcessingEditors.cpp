
#include "UI/Editors/ProcessingEditors.hpp"

#include <algorithm>

#include "AppState.hpp"
#include "ImGuiFD.h"
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"

namespace {
void renderSizePresetCombo(
    const char* label,
    Conversion::Dimensions::TextureSizePresets& selectedPreset) {
  const auto* selectedOption =
      Conversion::Dimensions::getTextureSizePresetOption(selectedPreset);
  const char* preview = selectedOption ? selectedOption->label : "Unknown";
  if (ImGui::BeginCombo(label, preview)) {
    for (const auto& option :
         Conversion::Dimensions::textureSizePresetOptions) {
      const bool isSelected = option.value == selectedPreset;
      if (ImGui::Selectable(option.label, isSelected)) {
        selectedPreset = option.value;
      }
      if (isSelected) ImGui::SetItemDefaultFocus();
    }
    ImGui::EndCombo();
  }
}
}  // namespace

void UI::Editors::renderImageInput(AppState& state) {
  ImGui::Text("Image Path");
  ImGui::InputText("path", &state.imageInputState.imagePath);

  if (ImGui::Button("Choose Image")) {
    ImGuiFD::OpenDialog("Choose Image", ImGuiFDMode_LoadFile,
                        state.workDir.c_str());
  }

  if (ImGuiFD::BeginDialog("Choose Image")) {
    if (ImGuiFD::ActionDone()) {
      if (ImGuiFD::SelectionMade()) {
        state.imageInputState.imagePath = ImGuiFD::GetSelectionPathString(0);
      }
      ImGuiFD::CloseCurrentDialog();
    }

    ImGuiFD::EndDialog();
  }
  ImGui::Checkbox("Enable Image downsizing",
                  &state.imageInputState.downsizeImage);
  ImGui::Checkbox("Preserve Aspect Ratio",
                  &state.imageInputState.preserveAspectRatio);

  auto& imageInput = state.imageInputState;
  renderSizePresetCombo("Downsize Preset", imageInput.downsizePreset);
  if (imageInput.downsizePreset ==
      Conversion::Dimensions::TextureSizePresets::Custom) {
    ImGui::InputInt("Custom Image Width", &imageInput.downsizeWith);
    ImGui::InputInt("Custom Image Height", &imageInput.downsizeHeight);
    imageInput.downsizeWith = std::max(1, imageInput.downsizeWith);
    imageInput.downsizeHeight = std::max(1, imageInput.downsizeHeight);
  } else {
    const auto targetSize = imageInput.targetSize();
    ImGui::Text("Downsize Target: %d x %d", targetSize.width,
                targetSize.height);
  }

  if (imageInput.sourceImageSize.width > 0 &&
      imageInput.sourceImageSize.height > 0) {
    const auto outputSize = imageInput.outputSize();
    ImGui::Text("Resulting Image Size: %d x %d", outputSize.width,
                outputSize.height);
  } else {
    ImGui::TextUnformatted("Resulting Image Size: unavailable");
  }
}

void UI::Editors::renderImageFiltering(AppState& state) {
  auto& settings = state.bilateralFilterSettings;

  ImGui::InputFloat("Sigma Color", &settings.preFilterSigmaColor);
  ImGui::InputFloat("Sigma Space", &settings.preFilterSigmaDepth);
  int kernelSize = static_cast<int>(settings.preFilterKernelSize);
  ImGui::InputInt("Kernel Size", &kernelSize);
  settings.preFilterKernelSize =
      static_cast<unsigned int>(std::max(1, kernelSize));
}

void UI::Editors::renderKMeansClustering(AppState& state) {
  auto& settings = state.kMeansSettings;
  ImGui::InputInt("Number of Clusters", &settings.kMeansClusters);
  ImGui::InputInt("Max Iterations", &settings.kMeansMaxIterations);
  ImGui::InputFloat("Error Threshold", &settings.kMeansErrorThreshold);
}

void UI::Editors::renderContourExtraction(AppState& state) {
  auto& settings = state.contourSettings;
  ImGui::InputFloat("Epsilon", &settings.epsilon);
  int minContourSize = static_cast<int>(settings.minContourSize);
  ImGui::InputInt("Min Contour Size", &minContourSize);
  settings.minContourSize =
      static_cast<unsigned int>(std::max(1, minContourSize));
}

void UI::Editors::renderTriangulation(AppState& state) {}

void UI::Editors::renderTextureRendering(AppState& state) {
  auto& settings = state.textureConversionSettings;
  ImGui::Checkbox("Use Average Color", &settings.useAverageColor);
  ImGui::Checkbox("Preserve Aspect Ratio##1", &settings.preserveAspectRatio);

  renderSizePresetCombo("Texture Size Preset", settings.textureSizePreset);
  if (settings.textureSizePreset == TextureSizePresets::Custom) {
    ImGui::InputInt("Texture Width", &settings.textureWidth);
    ImGui::InputInt("Texture Height", &settings.textureHeight);
  }

  const auto inputSize = state.imageInputState.pipelineImageSize;
  if (inputSize.width > 0 && inputSize.height > 0) {
    const auto outputSize = settings.outputSize(inputSize);
    ImGui::Text("Output Size: %d x %d", outputSize.width, outputSize.height);
  } else {
    ImGui::TextUnformatted("Output Size: unavailable (load a valid image)");
  }
}
