#!/usr/bin/env python3
"""Writes native/vulkan.c with the functions of Vulkan that source/graphics/vulkan.tempra calls.

Programs cannot be linked to Vulkan, because not every computer has it. So each function is found
while the program starts, and these small ones pass the calls on."""
import pathlib
import re

ROOT = pathlib.Path(__file__).parent.parent
HEADER = (ROOT / "native/include/vulkan/vulkan_core.h").read_text()
GLOBAL = {"vkCreateInstance"}


def main():
    used = sorted(set(re.findall(r"vk\.(vk[A-Z]\w+)\(", (ROOT / "source/graphics/vulkan.tempra").read_text())))
    lines = ["// Written by tools/vulkan.py. A change here is lost when it runs again.", "", '#include "../source/graphics/vulkan.h"', ""]
    kinds = {}
    for name in used:
        result, parameters = re.search(rf"VKAPI_ATTR (\w+) VKAPI_CALL {name}\((.*?)\);", HEADER, re.S).groups()
        parameters = " ".join(parameters.split())
        names = re.findall(r"(\w+)(?:\[\w*\])?(?:,|$)", parameters)
        first = parameters.split()[0]
        kinds[name] = "device" if first in ("VkDevice", "VkQueue", "VkCommandBuffer") else "instance"
        lines += [
            f"static PFN_{name} {name}_;",
            f"VKAPI_ATTR {result} VKAPI_CALL {name}({parameters})",
            "{",
            f"    {'return ' if result != 'void' else ''}{name}_({', '.join(names)});",
            "}",
            "",
        ]
    lines += ["static PFN_vkGetInstanceProcAddr find_;", "static PFN_vkGetDeviceProcAddr findInDevice_;", ""]
    lines += ["void alpineFindVulkan(PFN_vkGetInstanceProcAddr find)", "{", "    find_ = find;"]
    lines += [f'    {name}_ = (PFN_{name})find(0, "{name}");' for name in used if name in GLOBAL]
    lines += ["}", "", "void alpineUseInstance(VkInstance instance)", "{"]
    lines += ['    findInDevice_ = (PFN_vkGetDeviceProcAddr)find_(instance, "vkGetDeviceProcAddr");']
    lines += [f'    {name}_ = (PFN_{name})find_(instance, "{name}");' for name in used if kinds[name] == "instance" and name not in GLOBAL]
    lines += ["}", "", "void alpineUseDevice(VkDevice device)", "{"]
    lines += [f'    {name}_ = (PFN_{name})findInDevice_(device, "{name}");' for name in used if kinds[name] == "device"]
    lines += ["}", ""]
    (ROOT / "native/vulkan.c").write_text("\n".join(lines))
    print(f"{len(used)} functions")


main()
