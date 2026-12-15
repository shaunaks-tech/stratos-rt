SUMMARY = "Minimal Real-Time Linux image for Stratos-RT flight software"

require recipes-core/images/core-image-minimal.bb

IMAGE_FEATURES += "ssh-server-openssh debug-tweaks"

IMAGE_INSTALL:append = " \
    stratos-rt-fsw \
    rt-tests \
    procps \
    util-linux \
    gdbserver \
"
