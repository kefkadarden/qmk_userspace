# QMK Userspace (`kefkadarden`)

Personal [QMK Firmware](https://qmk.fm) external userspace repository containing custom keymaps and configurations.

## Keyboards

- **`planck/light`** — Keymap: `kefkadarden`

## Directory Structure

```text
.
├── keyboards/
│   └── planck/
│       └── light/
│           └── keymaps/
│               └── kefkadarden/
│                   ├── config.h
│                   ├── keymap.c
│                   └── rules.mk
└── qmk.json
```

## Setup on a New Machine

1. **Install and set up the QMK CLI** (if you haven't already):

   ```bash
   qmk setup
   ```

2. **Clone this repository:**

   ```bash
   git clone https://github.com ~/packages/qmk_userspaces
   ```

3. **Point QMK to this userspace directory:**

   ```bash
   qmk config user.overlay_dir="\$HOME/packages/qmk_userspaces"
   ```

4. **Verify userspace detection:**
   ```bash
   qmk userspace-doctor
   ```

## Building & Flashing

- **Compile all keymaps listed in `qmk.json`:**

  ```bash
  qmk userspace-compile
  ```

- **Compile the Planck Light keymap directly:**

  ```bash
  qmk compile -kb planck/light -km kefkadarden
  ```

- **Flash the firmware to the keyboard:**
  ```bash
  qmk flash -kb planck/light -km kefkadarden
  ```
