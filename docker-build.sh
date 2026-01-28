#!/bin/bash
# Build ansible firmware using Docker

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
DOCKER_DIR="$HOME/avr32-docker"

echo "Building ansible firmware..."

cd "$DOCKER_DIR"
docker-compose -f docker-compose-ansible.yml run --rm avr32-build make "$@"

echo ""
echo "Build complete! Generated files:"
ls -lh "$SCRIPT_DIR/src/ansible."{elf,hex,bin} 2>/dev/null || true

echo ""
echo "Firmware files location: $SCRIPT_DIR/src/"
echo "  - ansible.hex (for flashing)"
echo "  - ansible.elf (debug symbols)"
echo "  - ansible.bin (raw binary)"
