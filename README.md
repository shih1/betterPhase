# BetterPhase

A JUCE 8 audio plugin for automatic phase alignment and delay compensation between two audio signals.

## Features

- **Automatic Phase Detection**: Uses cross-correlation to detect phase differences between main and sidechain inputs
- **Auto Delay Compensation**: Automatically adjusts the main track delay to align with the sidechain reference
- **Real-time Monitoring**: Displays detected delay in milliseconds and correlation coefficient
- **Adjustable Parameters**:
  - Auto Compensate toggle
  - Sensitivity control (0-100%)
  - Max Delay range (1-1000ms)

## How It Works

BetterPhase analyzes the phase relationship between:

1. **Main Input**: The track where the plugin is inserted
2. **Sidechain Input**: A reference track (typically your master bus) routed via Ableton's sidechain

The plugin performs cross-correlation analysis to determine the optimal delay offset and applies smooth compensation to align the signals.

## Building the Plugin

### Prerequisites

- JUCE 8.x
- CMake 3.22 or higher
- C++17 compatible compiler
- Xcode (macOS) or Visual Studio (Windows) or GCC/Clang (Linux)

### Build Instructions

1. Clone JUCE 8 into the project directory:

```bash
git clone --branch 8.0.0 https://github.com/juce-framework/JUCE.git
```

2. Create a build directory:

```bash
mkdir build
cd build
```

3. Generate build files:

```bash
cmake ..
```

4. Build the plugin:

```bash
cmake --build . --config Release
```

The compiled plugin will be in `build/BetterPhase_artefacts/`

## Usage in Ableton Live

1. **Load the Plugin**: Insert BetterPhase on the track you want to delay-compensate
2. **Configure Sidechain**:
   - In the plugin's sidechain selector, choose your reference track (usually the Master)
   - Enable external sidechain routing in Ableton
3. **Enable Auto Compensate**: Toggle the "Auto Compensate" button
4. **Adjust Sensitivity**: Higher values require stronger correlation to apply compensation
5. **Set Max Delay**: Limit the maximum delay search range

### Monitoring

- **Detected Delay**: Shows the current delay offset in milliseconds
- **Correlation**: Indicates signal similarity (color-coded):
  - Green (>0.8): Strong correlation
  - Orange (0.5-0.8): Moderate correlation
  - Red (<0.5): Weak correlation

## Technical Details

- Cross-correlation algorithm for phase detection
- Linear interpolation for fractional sample delays
- Smoothed delay changes to avoid clicks
- Supports stereo and mono signals
- Optimized for real-time performance

## Project Structure

```
BetterPhase/
├── CMakeLists.txt
├── Source/
│   ├── PluginProcessor.h
│   ├── PluginProcessor.cpp
│   ├── PluginEditor.h
│   └── PluginEditor.cpp
└── JUCE/
```

## License

Specify your license here.

## Credits

Built with JUCE 8 Framework
