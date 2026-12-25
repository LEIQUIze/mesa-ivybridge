# Roadmap

Ideas, not promises, in order of estimated use. Say in an issue that you are working on one.

- Test on HD 2500 and on Ivy Bridge desktops.
- Move the series to the next Mesa release.
- Publish the rest of the probes.
- Conditional rendering in Vulkan (`VK_EXT_conditional_rendering`): the chip has the predicate, and the OpenGL driver uses it.
- `shaderFloat64` in Vulkan: the chip computes in double precision, and OpenGL already offers it.
- Logic operations on 8-bit and 16-bit integer colours, by drawing through a normalised view.
- Exact integer border colours, by testing in the shader whether the coordinate left the texture. Worth it only if a real program needs it.
- Find what hangs "8 samples, stencil, and depth from the shader". It means hanging a chip on purpose.

Not planned: VKD3D-Proton and full `descriptorIndexing` (the chip cannot address enough resources), support for other generations, sending patches to Mesa.
