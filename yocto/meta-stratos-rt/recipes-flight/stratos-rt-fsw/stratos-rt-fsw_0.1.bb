SUMMARY = "Stratos-RT Real-Time Flight and Guidance Daemon"
DESCRIPTION = "C++20 real-time flight/guidance control daemon with lock-free telemetry handoff"
LICENSE = "MIT"
LIC_FILES_CHKSUM = "file://${COMMON_LICENSE_DIR}/MIT;md5=0835ade698e0bcf8506ecda2f7b4f302"

# During local development, kas/base.yml uses externalsrc to point directly at
# the repository root so edits build immediately without pushing to a git remote.
# For release/CI builds, replace this with your git repository SRC_URI + SRCREV.
SRC_URI = "file://fgd.service"

inherit cmake systemd

EXTRA_OECMAKE += "-DSTRATOS_RT_BUILD_TESTS=OFF"

SYSTEMD_SERVICE:${PN} = "fgd.service"
SYSTEMD_AUTO_ENABLE:${PN} = "enable"

do_install:append() {
    install -d ${D}${systemd_system_unitdir}
    # Note: On Yocto >= 5.1 (styhead/walnascar), replace ${WORKDIR} with ${UNPACKDIR}.
    install -m 0644 ${WORKDIR}/fgd.service ${D}${systemd_system_unitdir}/fgd.service
}

FILES:${PN} += "${systemd_system_unitdir}/fgd.service"
