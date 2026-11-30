#include <iostream>

struct GreenhouseState {
    int moisture{ 0 };
    bool valveOpen{ false };
    int operations{ 0 };
    int waterUsed{ 0 };
};

bool canOpenValve(GreenhouseState state) {
    return !state.valveOpen && state.moisture < 60;
}

bool canPulseWater(GreenhouseState state) {
    return !state.valveOpen && state.moisture < 85;
}

GreenhouseState openValve(GreenhouseState state) {
    state.valveOpen = true;
    state.operations++;
    return state;
}

GreenhouseState closeValve(GreenhouseState state) {
    state.valveOpen = false;
    state.operations++;
    return state;
}

GreenhouseState pulseWater(GreenhouseState state) {
    state.moisture += 20;
    if (state.moisture > 100) state.moisture = 100;
    state.waterUsed += 5;
    state.operations++;
    return state;
}

void printTelemetry(GreenhouseState state) {
    std::cout << "Valve open: " << state.valveOpen << "\n";
    std::cout << "Moisture: " << state.moisture << "%\n";
    std::cout << "Water used: " << state.waterUsed << " L\n";
}

GreenhouseState handleAction(int code, GreenhouseState state) {
    if (code == 1) {
        state.operations++;
        std::cout << "Status\n";
        printTelemetry(state);
    }
    else if (code == 2) {
        if (canOpenValve(state)) {
            state = openValve(state);
            std::cout << "Valve opened\n";
            printTelemetry(state);
        }
        else {
            std::cout << "Open denied\n";
        }
    }
    else if (code == 3) {
        state = closeValve(state);
        std::cout << "Valve closed\n";
        printTelemetry(state);
    }
    else if (code == 4) {
        if (canPulseWater(state)) {
            state = pulseWater(state);
            std::cout << "Pulse completed\n";
            printTelemetry(state);
        }
        else {
            std::cout << "Pulse denied\n";
        }
    }
    else {
        std::cout << "Unknown action\n";
    }
    return state;
}

int main()
{
    GreenhouseState state;

    std::cout << "Moisture: ";
    if (!(std::cin >> state.moisture))
    {
        std::cout << "Input error\n";
        return 1;
    }
    if (state.moisture < 0 || state.moisture > 100)
    {
        std::cout << "Invalid moisture\n";
        return 2;
    }

    std::cout << std::boolalpha;
    while (state.operations < 8)
    {
        int code{ 0 };
        std::cout << "Action 0/1/2/3/4: ";
        if (!(std::cin >> code))
        {
            std::cout << "Input error\n";
            return 1;
        }

        if (code == 0) {
            break;
        }

        state = handleAction(code, state);
    }

    std::cout << "Operations: " << state.operations << "\n";
    std::cout << "Total water: " << state.waterUsed << " L\n";
    return 0;
}