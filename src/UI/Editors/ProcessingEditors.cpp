
#include "UI/Editors/ProcessingEditors.hpp"

#include <algorithm>

#include "AppState.hpp"
#include "ImGuiFD.h"
#include "imgui.h"
#include "misc/cpp/imgui_stdlib.h"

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

  ImGui::Text("Image Downsize Dimensions");
  ImGui::InputInt("Image Width", &state.imageInputState.downsizeWith);
  ImGui::InputInt("Image Height", &state.imageInputState.downsizeHeight);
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

  const auto* selectedPreset =
      Conversion::Dimensions::getTextureSizePresetOption(
          settings.textureSizePreset);
  const char* preview = selectedPreset ? selectedPreset->label : "Unknown";
  if (ImGui::BeginCombo("Texture Size Preset", preview)) {
    for (const auto& option :
         Conversion::Dimensions::textureSizePresetOptions) {
      const bool isSelected = option.value == settings.textureSizePreset;
      if (ImGui::Selectable(option.label, isSelected)) {
        settings.textureSizePreset = option.value;
      }
      if (isSelected) ImGui::SetItemDefaultFocus();
    }
    ImGui::EndCombo();
  }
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
