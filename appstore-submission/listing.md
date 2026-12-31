# Rebble store listing — Step Goals Plus

Submit via the **new Pebble / rePebble** developer stack (not the old Rebble zip tool):

- Dashboard: [developer.repebble.com/dashboard](https://developer.repebble.com/dashboard)
- Browse store: [apps.repebble.com](https://apps.repebble.com)
- Docs / CloudPebble: [developer.repebble.com](https://developer.repebble.com/), [cloudpebble.repebble.com](https://cloudpebble.repebble.com/)
- CLI: `pebble publish` (API default `https://appstore-api.repebble.com`) — can auto-capture screenshots/GIFs
- Or publish from CloudPebble (sidebar → Publish)

`rebble.io/submit` is deprecated. [dev-portal.rebble.io](https://dev-portal.rebble.io/) is the older Rebble portal; new apps for Time 2 should go through the rePebble dashboard / `pebble publish`.

## Base information

| Field | Value |
|-------|--------|
| **App Name** | Step Goals Plus |
| **Developer / company** | Yaron Sheffer |
| **UUID** | `3810b98e-0b86-4a04-9257-e5aa0ac49812` |
| **Website URL** | *(optional — e.g. your site)* |
| **Source Code URL** | https://github.com/yaronf/Pebble-Step-Goals-Plus |
| **Developer ID** | *(leave blank if first submission)* |
| **Type** | Watch app |
| **Category** | Health & Fitness |

## App description

See [`description.txt`](description.txt) (plain text for the store / `pebble publish --description`).

## Release notes

See [`release-notes.txt`](release-notes.txt).

## Assets in this folder

| File | Status | Notes |
|------|--------|--------|
| `description.txt` | Ready | Store listing blurb |
| `release-notes.txt` | Ready | v2.3.0 notes (permissions + celebration) |
| `banner-720x320.png` | Ready | 720×320 store banner |
| `Step-Goals-Plus.pbw` | Ready | Local SDK 4.44 build of v2.3.0 |
| `icons/icon-small-80.png` | Ready | 80×80 hiking boot |
| `icons/icon-large-144.png` | Ready | 144×144 hiking boot |
| `screenshots/` | Ready | Basalt / chalk / emery captures |

## Before you submit

1. Publish via [developer.repebble.com/dashboard](https://developer.repebble.com/dashboard) (upload icons, banner, screenshots, description, release notes, and `Step-Goals-Plus.pbw`), or:
   ```bash
   pebble login
   pebble publish \
     --name "Step Goals Plus" \
     --description "$(cat appstore-submission/description.txt)" \
     --source https://github.com/yaronf/Pebble-Step-Goals-Plus \
     --category "Health & Fitness" \
     --icon-small appstore-submission/icons/icon-small-80.png \
     --icon-large appstore-submission/icons/icon-large-144.png \
     --release-notes "$(cat appstore-submission/release-notes.txt)" \
     --screenshots appstore-submission/screenshots/*.png \
     --is-published
   ```
   (`pebble publish` can also build/upload from the project if you use the CLI workflow instead of CloudPebble.)

**Note:** Installing this build side-by-side with an older copy that used the upstream UUID will appear as a separate app. Persist data does not carry over between UUIDs.
