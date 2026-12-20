import pathlib

from conan import ConanFile
from conan.tools.files import copy


class MswprRecipe(ConanFile):
    settings = 'os', 'compiler', 'build_type', 'arch'
    generators = 'CMakeDeps'
    default_options = {
        'sdl_image/*:with_jxl': False,
        'sdl_image/*:with_libjpeg': False,
        'sdl_image/*:with_libtiff': False,
        'sdl_image/*:with_libpng': False,
        'sdl_image/*:with_libwebp': False,
        'sdl_image/*:with_avif': False,

        # SDL options
        # Subsystems
        'sdl/*:audio': False,
        'sdl/*:video': True,
        'sdl/*:gpu': False,
        'sdl/*:render': True,
        'sdl/*:camera': False,
        'sdl/*:joystick': False,
        'sdl/*:haptic': False,
        'sdl/*:hidapi': False,
        'sdl/*:power': False,
        'sdl/*:sensor': False,
        'sdl/*:dialog': False,
        'sdl/*:tray': False,
        # Audio
        # Linux only
        'sdl/*:alsa': False,
        'sdl/*:pulseaudio': False,
        'sdl/*:sndio': False,
        # Video
        'sdl/*:opengl': False,
        'sdl/*:opengles': False,
        'sdl/*:x11': False,
        'sdl/*:xcursor': False,
        'sdl/*:xdbe': False,
        'sdl/*:xinput': False,
        'sdl/*:xfixes': False,
        'sdl/*:xrandr': False,
        'sdl/*:xscrnsaver': False,
        'sdl/*:xshape': False,
        'sdl/*:xsync': False,
        'sdl/*:wayland': False,
        'sdl/*:vulkan': False,
        'sdl/*:metal': False,
        'sdl/*:directx': False,
        # Hidapi
        'sdl/*:libusb': False,
        # Other
        'sdl/*:libudev': False,
        'sdl/*:dbus': False,
        'sdl/*:libiconv': False,
    }

    def configure(
        self,
    ):
        self.options['sdl_image/*'].shared = self.settings.os != 'Emscripten'
        self.options['sdl/*'].shared = self.settings.os != 'Emscripten'

        self.options['sdl/*'].x11 = self.settings.os == 'Linux'
        self.options['sdl/*'].xinput = self.settings.os == 'Linux'

    def requirements(
        self,
    ):
        self.requires('gtest/1.18.0')
        self.requires('sdl/3.4.16')
        self.requires('sdl_image/3.4.4')
        self.requires('spdlog/1.17.0')
        self.requires('imgui/1.92.5')

    def _copy_imgui_backends(
        self,
    ):
        imgui_bindings_dir = pathlib.Path(
            self.dependencies['imgui'].package_folder) / 'res' / 'bindings'
        imgui_output_dir = pathlib.Path(
            self.build_folder).parent / 'imgui' / 'backends'

        copied_files = list()
        for pattern in ['*sdl3*', '*sdlrenderer3*']:
            copied_files += copy(
                self,
                pattern=pattern,
                src=imgui_bindings_dir,
                dst=imgui_output_dir
            )

        self.output.info(f'Copied ImGui files: {copied_files}')

    def generate(
        self,
    ):
        self._copy_imgui_backends()

        if not self.settings.os == 'Windows':
            return

        for dep in self.dependencies.values():
            if dep.cpp_info.bindirs:
                dst_folder = pathlib.Path(self.build_folder).parent
                extension = 'dll'
                self.output.info(
                    f'Looking by mask *.{extension} in bindir: {dep.cpp_info.bindir}')
                copied_files = copy(
                    self,
                    pattern=f'*.{extension}',
                    src=dep.cpp_info.bindir,
                    dst=dst_folder
                )
                self.output.info(f'Copied files: {copied_files}')
