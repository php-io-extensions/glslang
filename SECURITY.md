# Security Policy

## Supported versions

ext-glslang is pre-1.0. No 0.x release receives security fixes or advisories; fixes land in the
next release line. Security support starts with 1.0.

| Version | Security fixes |
|---------|----------------|
| < 1.0   | No             |

## Reporting a vulnerability

Please don't open a public issue for a security problem.

Report it privately through GitHub: the **Report a vulnerability** button on the
[php-io-extensions/glslang](https://github.com/php-io-extensions/glslang) repository's **Security** tab.
If that isn't available, email **info@projectsaturnstudios.com**.

Include what you found, the affected version, your platform, PHP build (NTS or ZTS), the glslang
version (`php --ri glslang`), the shader source that triggers it if you can share it, and the
smallest PHP script that shows it. Reports are read and weighed for the release line in development;
before 1.0 there is no response-time commitment.

A defect in glslang or SPIRV-Tools itself belongs with the Khronos glslang or SPIRV-Tools project.
Report it here as well when ext-glslang should guard against it.

## Security model

ext-glslang binds glslang's C API one to one: it passes what PHP gives it to glslang and does not
validate shader source, so it is exactly as robust as the glslang and SPIRV-Tools it is built with.
Keep them patched: on Linux they are linked into the module, so a glslang or SPIRV-Tools fix needs
the module rebuilt; on macOS the module links Homebrew's shared glslang.

- **Refusals.** glslang reads the objects, stages, lengths and counts it is given without checking
  them. The extension refuses a call only where glslang would read memory it should not: a shader or
  program that holds NULL, a program whose shader was deleted, a program whose link failed, a stage
  the program has no intermediate for, an input without resources, a binding count past its list, a source text length
  past its string, and an include result without a name or with a length past its data. Each refusal
  is a `ValueError`, and each has a probe test that shows the crash without it.
- **Kept pointers.** glslang keeps a shader's code and preamble by pointer; the extension owns its
  own copies until the shader is deleted, so PHP strings going away never leave glslang reading
  freed memory.
- **Include callbacks.** glslang calls them synchronously, on the calling thread, during
  `glslang_shader_preprocess()`. The header data they answer is held until glslang releases it.
- **Pass-through.** Calls glslang makes safe on NULL (a second `glslang_*_delete()`, a NULL resolver
  or mapper) reach it unchanged.
- **Addresses.** `fromPointer()` trusts any address it is given. Never pass it an integer from
  untrusted input.

A report is in scope when ext-glslang itself reads or writes memory it should not, leaks, or crashes
on a call that its README does not document as a pass-through.
