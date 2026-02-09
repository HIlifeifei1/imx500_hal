### How to build

```bash
source /opt/fsl-imx-wayland/5.15-kirkstone/environment-setup-armv8a-poky-linux
(mkdir build && cd build && cmake .. \
-DCMAKE_BUILD_TYPE=Release \
-DCMAKE_INSTALL_PREFIX=../../../../public/component/imx500/external \
&& make esdk && make install/strip)
```

