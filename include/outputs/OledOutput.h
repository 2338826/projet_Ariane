#pragma once

#include "../interfaces/IOutputTarget.h"
#include "../services/DisplayService.h"

class OledOutput : public IOutputTarget
{
private:
    DisplayService &display;

public:
    OledOutput(DisplayService &display);

    void begin() override;
    bool send(const SensorData &data) override;
    String getName() const override;
};