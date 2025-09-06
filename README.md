# Zephyr RTOS Project Guide

## Overview

Zephyr is a modern real-time operating system (RTOS) that combines:

- **RTOS** - Real-time operating system core
    
- **Libs** - Additional libraries and components
    
- **conf** - Configuration system
    

## Key Components

- **Devicetree** - Hardware description and configuration
    
- **Kconfig** - Software feature selection system
    
- **CMake** - Build system that uses Ninja as the backend
    
- **West** - Command-line utility for Zephyr development
    

## Installation

Follow the official Zephyr installation guide for Linux:  
[https://docs.zephyrproject.org/latest/develop/getting_started/installation_linux.html](https://docs.zephyrproject.org/latest/develop/getting_started/installation_linux.html)

## Project Structure

- **west.yml** - Manifest file defining project dependencies
    
- **prj.conf** - Kconfig project configuration
    
- **CMakeLists.txt** - CMake build configuration
    

## Configuration Files

Generated configuration files are located under:  
`app/build/config/`

## Board Configuration

You can configure multiple boards and set various configurations (like enabling a shell) through board-specific files.

## Native Simulation Hello world 

i copied the sample project form here [link](https://github.com/zephyrproject-rtos/zephyr/tree/main/samples/hello_world)
**project init:**
```bash 
mkdir my_proj && cd my_project 
touch CMakelists.txt prj.conf west.yml 
mkdir src && touch src/main.c 
west init 
```
**Building:**

```
west build -b native_sim .
```

**Running:**

```
./build/zephyr/zephyr.exe
```

## Devicetree Overlays

Device tree overlays allow you to modify the base device tree. They start from the root and can add/modify nodes and subnodes:

Example overlay structure:

```
// #include "aa.overlay"

/ {
    my-node { // node name
        my_subnode_label: my-subnode { // subnode with label
            my-property = <8>;
            my-other-prop = "hello";
        };
    };
};

/* You can also override existing peripherals */
&uart {
    baud-rate = <9600>;
};

```

You can place device tree files in the project root, which will apply to all boards in the project.

## Device Tree Bindings

- Defined using YAML files with `.yml` or `.yaml` extension
    
- Located in `dts/bindings/`
    
- Naming convention: `vendor,node.yaml`
    
- Must include a `compatible` property to match nodes with their bindings


## 📝 Device Tree Concepts

### **Phandle**: Pointer to a device tree node

- References other nodes in the device tree
    
- Used to create relationships between devices

### **Always check configuration**:

```
build/zephyr/.config
```
>note 
> to search for all the configuration [link](https://docs.zephyrproject.org/latest/kconfig.html)
## GPIO Configuration

#### GPIO Keys for buttons:
- Compatible string: `gpio-keys`
>note 
>this can be found under `zephyr/dts/bindings/input/gpio-keys.yaml`

#### GPIO LEDs for LEDs:
- Compatible string: `gpio-leds`
>note 
>this can be found under `zephyr/dts/bindings/led/gpio-leds.yaml`


```dts
/ {
    node_label: node_name {
        compatible = "compatible-string"; // "gpio_keys"
        property = value;
        gpios = <&gpio0 pin flags>;
    };
};
```

and add in `prj.conf`
```
CONFIG_GPIO=y
```
