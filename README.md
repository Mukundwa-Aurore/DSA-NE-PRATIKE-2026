# Smart Parking Management System — Kigali City

A console-based parking management application built in C++ for the Kigali City parking use case. The system lets a parking attendant configure slots, register vehicle entry and exit, manage tariffs, and run reports — all through numbered menus with strict input validation.

**Developer:** Aurore  
**Storage:** Auto-saved to the `data/` folder as `.txt` files (persists between runs)

---

## What This Project Does

This program simulates a real parking lot operation:

1. **Configure slots** — Create parking spaces with a unique ID, vehicle type (Motorcycle, Car, or Truck), and zone (A, B, or C).
2. **Register entry** — Park a vehicle with a valid Rwanda plate number; the system assigns the first available matching slot.
3. **Register exit** — Look up a parked vehicle, calculate the fee (partial hours round up to a full hour), print a receipt, and free the slot.
4. **Manage prices** — View current tariffs and update them. Motorcycle and Car have default rates; **Truck has no default** and must be set via menu 5 before a truck can exit.
5. **Reports** — View available slots, all slots, currently parked vehicles, transaction history, total revenue, and search by plate.

The system uses **OOP** (`ParkingSlot`, `Vehicle`, `Car`, `Motorcycle`, `Truck`, `ParkingManager`) and **STL containers** (`vector` for slots and history, `map` for parked vehicles and rates).

---

## Compile & Run

```bash
g++ -std=c++11 main.cpp -o parking_system.exe
parking_system.exe
```

Press **Enter** on the welcome screen, then use menu numbers **0–11**.

---

## Data Files (`data/` folder)

| File | Contents |
|------|----------|
| `slots.txt` | All parking slots (ID, type, zone, occupied) |
| `parked.txt` | Currently parked vehicles |
| `history.txt` | Completed exit transactions with fees |
| `rates.txt` | Tariffs per vehicle type |
| `operations.txt` | Append-only log of every action (timestamped) |

Data saves automatically after each change and again on exit (menu 0).

---

## Input Reference

| When asked | You type | Result |
|------------|----------|--------|
| Main menu | `0`–`11` | Navigate to feature |
| Vehicle type | `1` | Motorcycle (500 RWF/hr default) |
| Vehicle type | `2` | Car (1000 RWF/hr default) |
| Vehicle type | `3` | Truck (no default — set in menu 5) |
| Zone | `1` / `2` / `3` | Zone A / B / C |
| Plate | `RAB123A` | RA + letter + 3 digits + letter, no spaces |

---

## Architecture

Open **`index.html`** in a browser for the full navigation map showing every menu, sub-input, validation branch, error path, and in-memory data flow.

---

## Test Data — Step-by-Step Walkthrough

Use this sequence to exercise **every menu and validation path**.

### Step 1 — Add slots (Menu `1`, repeat 4 times)

| # | Slot ID | Vehicle (`1/2/3`) | Zone (`1/2/3`) |
|---|---------|---------------------|----------------|
| 1 | `M01` | `1` Motorcycle | `1` Zone A |
| 2 | `C01` | `2` Car | `2` Zone B |
| 3 | `T01` | `3` Truck | `3` Zone C |
| 4 | `C02` | `2` Car | `1` Zone A |

**Also test errors on menu 1:**
- Enter `M01` again → *"Slot ID already exists"*
- Enter `X` as slot ID → rejected (too short)
- Enter `bad-id` → rejected (non-alphanumeric)

### Step 2 — View prices (Menu `4`)

Expected output:
- Motorcycle: **500** RWF/hr
- Car: **1000** RWF/hr
- Truck: **Not set**

### Step 3 — Set truck tariff (Menu `5`)

| Input | Value |
|-------|-------|
| Vehicle | `3` Truck |
| Rate | `2000` |

### Step 4 — Register entries (Menu `2`, repeat 3 times)

| # | Plate | Vehicle (`1/2/3`) | Assigned slot |
|---|-------|-------------------|---------------|
| 1 | `RAB123A` | `2` Car | C01 |
| 2 | `RAE456B` | `1` Motorcycle | M01 |
| 3 | `RAI789C` | `3` Truck | T01 |

**Also test errors on menu 2:**
- Enter `RAB123A` again → *"Vehicle already parked"*
- Enter `RAB 123A` (with space) → rejected
- Park a 4th car when only C02 is free, then try a 5th → *"No available Car slot"*

### Step 5 — View reports (Menus `6`–`8`)

| Menu | What to check |
|------|---------------|
| `6` Available Slots | Should show **C02** only (others occupied) |
| `7` All Slots | M01, C01, T01 = Occupied · C02 = Available |
| `8` Parked Vehicles | 3 vehicles listed |

### Step 6 — Search (Menu `11`)

| Plate | Expected |
|-------|----------|
| `RAB123A` | Status: **PARKED**, slot C01 |
| `RAZ999Z` | **Not found** (never entered) |

### Step 7 — Exit vehicles (Menu `3`)

| Plate | Expected |
|-------|----------|
| `RAE456B` | Receipt: 1 hr × 500 = **500 RWF**, M01 freed |
| `RAB123A` | Receipt: 1 hr × 1000 = **1000 RWF**, C01 freed |

**Truck exit test (before setting tariff):** If you skip Step 3 and try to exit `RAI789C` → *"No tariff set for Truck! Use menu 5"*

After Step 3, exit truck:

| Plate | Expected |
|-------|----------|
| `RAI789C` | Receipt: 1 hr × 2000 = **2000 RWF**, T01 freed |

### Step 8 — History & revenue (Menus `9`–`10`)

| Menu | Expected |
|------|----------|
| `9` History | 3 rows (RAE456B, RAB123A, RAI789C) with fees |
| `10` Revenue | **3500 RWF** total, 3 transactions |

### Step 9 — Search after exit (Menu `11`)

| Plate | Expected |
|-------|----------|
| `RAB123A` | Status: **EXITED**, fee 1000 RWF |

### Step 10 — Update price (Menu `5`)

| Input | Value |
|-------|-------|
| Vehicle | `2` Car |
| Rate | `1500` |

Menu `4` should now show Car at **1500** RWF/hr. Past history fees stay unchanged.

### Step 11 — Invalid input checks

| Where | Type | Expected |
|-------|------|----------|
| Main menu | `abc` | Retry with error |
| Main menu | `99` | Retry with error |
| Vehicle menu | `5` | Retry with error |
| Menu 5 | `-100` | Retry — must be positive |

### Step 12 — Exit program (Menu `0`)

Program closes and saves all files. **Restart** and confirm data is still there (menus 7, 8, 9). Check `data/operations.txt` for the full activity log.

---

