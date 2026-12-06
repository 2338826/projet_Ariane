#pragma once
#include "../interfaces/IInputSource.h"
#include "../interfaces/IOutputTarget.h"
#include "../include/services/SystemStateService.h"

const int MAX_INPUTS = 10;
const int MAX_OUTPUTS = 10;

class Application
{
private:
    IInputSource *inputs[MAX_INPUTS];
    IOutputTarget *outputs[MAX_OUTPUTS];
    SystemStateService &stateService;

    int inputCount;
    int outputCount;

    unsigned long lastDiagnosticMs;
    unsigned long diagnosticIntervalMs;

    void updateInputs();
    void updateDiagnostic();

public:
    Application(unsigned long diagnosticIntervalMs, SystemStateService &stateService);

    void addInput(IInputSource *input);
    void addOutput(IOutputTarget *output);

    void begin();
    void update();
};
