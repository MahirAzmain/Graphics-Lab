# Gymnasium Lighting System Implementation

## Summary

Successfully implemented a comprehensive lighting system for the Gymnasium graphics project with all requested features.

## Implemented Features

### 1. Multiple Lighting Types ✓
- **Directional Light**: Simulates sunlight with parallel rays
- **Point Lights**: 4 point lights positioned around the room for ambient illumination
- **Spot Light**: Camera-mounted flashlight with single cut-off angle (12.5°)
- **Emissive Light**: Support for self-illuminating objects

### 2. Lighting Components ✓
Implemented Phong lighting model with:
- Ambient lighting
- Diffuse lighting  
- Specular lighting with shininess control

### 3. Key Controls ✓
- **Key 1**: Toggle Directional Light On/Off
- **Key 2**: Toggle Point Lights On/Off
- **Key 3**: Toggle Spot Light On/Off
- **Key 5**: Toggle Ambient Light Component
- **Key 6**: Toggle Diffuse Light Component
- **Key 7**: Toggle Specular Light Component

### 4. Custom glm::rotate Function ✓
Implemented `myRotate()` function using Rodrigues' rotation formula:
- Takes matrix, angle, and axis as parameters
- Constructs rotation matrix mathematically
- Located in main.cpp after function prototypes

### 5. 4-Viewport System ✓
Screen divided into 4 equal parts with different lighting modes:
- **Top-Left**: Combined Lighting (all enabled features)
- **Top-Right**: Ambient Only
- **Bottom-Left**: Diffusive Only
- **Bottom-Right**: Directional Light Only

### 6. Console Output ✓
Comprehensive control instructions printed at program start including:
- All lighting controls
- Viewport mode descriptions
- Camera controls
- Equipment simulation controls

## Technical Implementation

### Shader Files
- **lighting.vs**: Vertex shader with normal transformation
- **lighting.fs**: Fragment shader implementing Phong lighting model
  - Supports multiple light types simultaneously
  - Individual control over ambient/diffuse/specular components
  - Attenuation for point and spot lights

### Modified Files
- **main.cpp**: 
  - Added lighting control variables
  - Implemented 4-viewport rendering system
  - Custom myRotate function
  - setupLighting() and renderScene() functions
  - Updated key handlers for lighting controls
  
- **Cube.h, Rectangle.h, Cylinder.h, Sphere.h**: 
  - Updated drawColor() methods to set material properties
  
### Light Configuration
- **Directional Light**: Direction(-0.2, -1.0, -0.3)
- **Point Lights**: 4 lights at corners of room ceiling (y=4.0)
- **Spot Light**: Follows camera position and direction
- **All lights**: Configurable ambient, diffuse, specular colors

## Equipment Controls Update
- **Key 0**: Exercise Bike Animation
- **Key 9**: Treadmill Animation
- **Key 8**: Stair Climber Animation
- **Key 4**: Elliptical Machine Animation

## Building and Running
```bash
cd build
cmake ..
make
./bin/Gymnasium
```

## Features Verification
✅ Multiple point lights, directional light, spot light, emissive light support
✅ Keys 1-3 control light types
✅ Keys 5-7 control lighting components
✅ Custom glm::rotate implementation (myRotate)
✅ 4-viewport system with different lighting modes
✅ Console control printout
✅ Project builds successfully
✅ Application runs successfully
