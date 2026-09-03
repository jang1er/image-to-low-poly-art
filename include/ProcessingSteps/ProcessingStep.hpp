#pragma once

template <typename T>
class IProcessingStep {
 public:
  virtual ~IProcessingStep() = default;
  // check if the step needs to be reprocessed
  virtual bool stateChanged() = 0;
  // return the result of the step
  virtual T& getResult() = 0;
};
