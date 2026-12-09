// =========================================================================
// BOTTOM-FAN HORN-FINNED AIR PURIFIER + FLUSH ACTIVELY-COOLED ELECTRONICS
// Fits: ZELKEY 200x290 Filter + ARCTIC P14 Pro PST (140x140x27mm)
//       + PMS7003T w/ Green Adapter PCB + ESP32 + MINI560 Pro + PD + 3A Fuse
// =========================================================================

// Select what to render:
//   "assembly"          -> Full 3D preview (includes reference-only black cage)
//   "exhaust_base"      -> Part 1: Vented exhaust base + cooling louvers + cone
//   "fan_housing"       -> Part 2: Bottom fan pocket + lower horn fins (GAP FIXED)
//   "top_crown"         -> Part 3: Full 360-deg aggressive horn-finned crown
//   "top_seal_disc"     -> Part 4: Solid drop-in airtight top seal disc
//   "electronics_pod"   -> Part 5: Flush desk-aligned actively-cooled box
//   "pod_main_lid"      -> Part 6: Main lid for electronics pod
//   "pod_service_hatch" -> Part 7: Pop-off hatch for PD Board + 3A Fuse
//   "net_cage_half"     -> Part 8: Optional printable interlocking net cage half
part = "assembly";

$fn = 96;

// --- Filter & Fan Dimensions ---
filter_od       = 200.0;
filter_h        = 290.0;
filter_socket_d = 201.6;    // Slip-fit for 200mm ZELKEY filter

fan_w           = 140.6;    // ARCTIC P14 Pro PST (140x140x27mm)
fan_bore_d      = 136.0;
fan_hole_dist   = 125.0;
fan_screw_d     = 4.5;

// --- Shell & Aggressive Horn-Fin Parameters ---
wall            = 2.2;
shell_od        = filter_socket_d + 2*wall; // 206.0 mm
crown_top_d     = 218.0;
dock_y          = 105.0;    // Flat rear mounting plane for electronics_pod

eb_h            = 46.0;     // Exhaust base height
fh_h            = 44.0;     // Fan housing height
tc_h            = 24.0;     // Top crown shell height

fin_count       = 36;
fin_w           = 2.2;
fin_out         = 11.0;
fin_rise        = 9.0;

// --- Updated Electronics Pod Parameters (Flush with Base, Z=0..84mm) ---
pod_wall        = 2.0;
pod_floor       = 2.4;
pod_lid_t       = 2.0;
pod_div_t       = 1.6;
pod_inner_x     = 120.0;    // Expanded for PMS7003T + green adapter PCB
pod_inner_y     = 80.0;     // Matches lower base+fan height
pod_inner_z     = 24.0;     // Change to 30.0 if using straight Dupont plugs on ESP32
pod_outer_x     = pod_inner_x + 2*pod_wall; // 124.0 mm
pod_outer_y     = pod_inner_y + 2*pod_wall; // 84.0 mm
pod_outer_z     = pod_inner_z + pod_floor;  // 26.4 mm
lid_tol         = 0.35;

// --- Component Bay Sizes (Updated for PMS7003T + Green Adapter PCB) ---
pms_x  = 66.0;  pms_y  = 44.0; // PMS7003T + green adapter + header pins
pd_x   = 32.0;  pd_y   = 22.0; // PD Trigger (horizontal, USB-C exits right)
fuse_x = 18.0;  fuse_y = 22.0; // 3A Fuse bay next to PD Trigger
buck_x = 34.0;  buck_y = 20.0; // MINI560 Pro (horizontal in cooling path)
esp_x  = 52.0;  esp_y  = 30.0; // ESP32 DevKit V1 (Micro-USB exits right)

// =========================================================================
// RENDER ROUTER
// =========================================================================
if (part == "assembly") {
    // 1. Exhaust Base (Z = 0..46)
    color("WhiteSmoke") exhaust_base();

    // 2. Fan Housing (Z = 43.5..87.5)
    translate([0, 0, eb_h - 2.5])
        color("WhiteSmoke") fan_housing();

    // 5, 6, 7. Flush Base-Aligned Electronics Pod (Z = 0..84, Back at Y=105)
    translate([pod_outer_x/2, dock_y, 0])
        rotate([90, 0, 180]) {
            color("SteelBlue") electronics_pod();
            color("LightSteelBlue") translate([0, 0, pod_outer_z + 0.5]) {
                pod_main_lid();
                pod_service_hatch();
            }
        }

    // Filter rests on fan_housing internal shelf at Z = 75.5
    filter_z0 = (eb_h - 2.5) + 32.0;

    // Reference-only outer black spiral cage
    color("DimGray", 0.9)
        translate([0, 0, (eb_h - 2.5) + fh_h])
            reference_net_cage();

    // Translucent blue ZELKEY filter preview
    %color("SteelBlue")
        translate([0, 0, filter_z0])
            cylinder(d=filter_od, h=filter_h);

    // 3 & 4. Full 360-deg Horn-Finned Top Crown + Airtight Seal Disc
    translate([0, 0, filter_z0 + filter_h - 12.0]) {
        color("WhiteSmoke") top_crown();
        color("DimGray") translate([0, 0, 15.0]) top_seal_disc();
    }
} else if (part == "exhaust_base") {
    exhaust_base();
} else if (part == "fan_housing") {
    fan_housing();
} else if (part == "top_crown") {
    top_crown();
} else if (part == "top_seal_disc") {
    top_seal_disc();
} else if (part == "electronics_pod") {
    electronics_pod();
} else if (part == "pod_main_lid") {
    pod_main_lid();
} else if (part == "pod_service_hatch") {
    pod_service_hatch();
} else if (part == "net_cage_half") {
    net_cage_half();
}

// =========================================================================
// REFERENCE ONLY: OUTER BLACK SPIRAL NET CAGE (Preview Only — Do Not Print)
// =========================================================================
module reference_net_cage() {
    cage_id  = filter_od + 2.0;
    strand_t = 2.0;
    cage_od  = cage_id + 2 * strand_t;
    cage_h   = filter_h - 24.0;
    strands  = 12;

    for (z = [0, cage_h - 3]) {
        translate([0, 0, z])
            difference() {
                cylinder(d=cage_od, h=3, $fn=64);
                translate([0, 0, -0.5]) cylinder(d=cage_id, h=4, $fn=64);
            }
    }
    for (dir = [-1, 1]) {
        linear_extrude(height=cage_h, twist=dir * 150, slices=48)
            for (i = [0 : strands - 1]) {
                rotate([0, 0, i * (360 / strands)])
                    translate([cage_id/2 + strand_t/2, 0, 0])
                        square([strand_t, strand_t], center=true);
            }
    }
}

// =========================================================================
// PART 1: 25-DEG OPEN PILLAR EXHAUST BASE + COOLING LOUVERS (0 Supports)
// =========================================================================
module exhaust_base() {
    floor_t      = 2.4;
    bot_ring_h   = 5.5;
    top_ring_h   = 6.5;
    pillar_h     = eb_h - bot_ring_h - top_ring_h; // 34.0 mm open span
    r_out        = shell_od / 2;
    r_in         = r_out - wall - 1.5;

    pillar_count = 12;    // 12 pillars across the 280-deg front exhaust
    pillar_w     = 6.5;   // Pillar width (mm)
    lean_twist   = 11.0;  // ~25-deg lean over 34mm height at R=103mm
    cone_d       = 135.0; // Wide deflector cone base diameter

    difference() {
        union() {
            // 1. Chamfered bottom floor + ring
            cylinder(d1=shell_od - 5.0, d2=shell_od, h=2.5);
            translate([0, 0, 2.5])
                cylinder(d=shell_od, h=bot_ring_h - 2.5);

            // 2. Top seating ring (for fan_housing)
            translate([0, 0, eb_h - top_ring_h])
                cylinder(d=shell_od, h=top_ring_h);

            // 3. 12 Swept 25-deg Open Pillars (Front 280 deg)
            translate([0, 0, bot_ring_h - 0.5])
                linear_extrude(height=pillar_h + 1.0, twist=lean_twist, slices=24)
                    for (i = [0 : pillar_count - 1]) {
                        ang = 135 + i * (270 / (pillar_count - 1));
                        rotate([0, 0, ang])
                            translate([r_in, -pillar_w/2, 0])
                                square([r_out - r_in, pillar_w]);
                    }

            // 4. Solid Rear Shield Wall (50..130 deg) + Flat Electronics Dock
            intersection() {
                cylinder(d=shell_od, h=eb_h);
                rotate([0, 0, 90])
                    linear_extrude(height=eb_h)
                        polygon([[0,0], [120, -100], [120, 100]]);
            }
            translate([-46, r_out - 6, 0])
                cube([92, dock_y - (r_out - 6), eb_h]);
        }

        // Hollow inner exhaust chamber
        translate([0, 0, floor_t])
            cylinder(d=r_in * 2, h=eb_h);

        // Top locating socket for fan_housing (2.5mm deep)
        translate([0, 0, eb_h - 2.5])
            cylinder(d=filter_socket_d, h=3.0);

        // ACTIVE COOLING LOUVER SLOTS -> Aligned below PMS7003T baffle
        for (z = [6, 14]) {
            translate([-34, r_out - 10, z])
                cube([52, 20, 4.0]);
        }

        // 2x Lower M3 Mounting Holes for Electronics Pod
        for (sx = [-40, 40]) {
            translate([sx, r_out - 10, 12])
                rotate([-90, 0, 0])
                    cylinder(d=3.4, h=20);
        }

        // 4 shallow recesses for stick-on rubber feet
        for (a = [45 : 90 : 315]) {
            rotate([0, 0, a])
                translate([r_out - 24, 0, -0.1])
                    cylinder(d=14.0, h=0.7);
        }
    }

    // Solid Airflow Deflector Cone (print with 10-15% Lightning or Gyroid infill)
    translate([0, 0, floor_t - 0.1])
        cylinder(d1=cone_d, d2=16.0, h=34.0);
}

// =========================================================================
// PART 2: BOTTOM FAN HOUSING + LOWER HORN FINS (GAP FIXED, 0 Supports)
// =========================================================================
module fan_housing() {
    deck_t  = 2.4;
    fan_top = deck_t + 29.6; // 32.0 mm
    r_out   = shell_od / 2;

    difference() {
        union() {
            cylinder(d=filter_socket_d - 0.8, h=2.5);
            translate([0, 0, 2.5])
                cylinder(d1=filter_socket_d - 0.8, d2=shell_od, h=2.6);
            translate([0, 0, 5.1])
                cylinder(d=shell_od, h=fh_h - 5.1);

            // Matching Aggressive Devil-Horn Fins (skipping rear pod zone)
            for (i = [0 : fin_count - 1]) {
                ang = i * (360 / fin_count);
                if (ang < 60 || ang > 120) {
                    rotate([0, 0, ang])
                        rotate([90, 0, 0])
                            linear_extrude(height=fin_w, center=true)
                                polygon(points=[
                                    [r_out - 2.0,           5.0],
                                    [r_out + 1.0,           8.0],
                                    [r_out + fin_out*0.7,  28.0],
                                    [r_out + fin_out,      fh_h + 1.0],
                                    [r_out + fin_out - 2.0, fh_h + fin_rise*0.7],
                                    [r_out + 2.5,          fh_h + fin_rise*0.7],
                                    [r_out - 1.5,          fh_h - 0.5],
                                    [r_out - 2.0,          12.0]
                                ]);
                }
            }

            // Flat rear docking spine flush with Y = dock_y (105mm)
            hull() {
                translate([-46, r_out - 4, 4.0])
                    cube([92, 4.0, 2.0]);
                translate([-46, r_out - 4, 10.0])
                    cube([92, dock_y - (r_out - 4), fh_h - 12.0]);
            }
        }

        // Hollow interior above fan deck (tapered at bottom to eliminate 0.5mm air gap)
        translate([0, 0, deck_t])
            cylinder(d1=filter_socket_d - 4.6, d2=filter_socket_d, h=2.7);
        translate([0, 0, 5.05])
            cylinder(d=filter_socket_d, h=fh_h);

        // 136mm fan bore + 4x M4 mounting holes
        translate([0, 0, -0.5])
            cylinder(d=fan_bore_d, h=deck_t + 1);
        for (sx = [-1, 1], sy = [-1, 1]) {
            translate([sx * fan_hole_dist/2, sy * fan_hole_dist/2, -0.5])
                cylinder(d=fan_screw_d, h=deck_t + 1);
        }

        // Hidden Fan-Wire Tunnel into Top-Right Wiring Bay of Electronics Pod
        translate([-30, r_out - 10, 22.0])
            cube([14, 18, 12]);

        // 2x Upper M3 Mounting Holes for Electronics Pod
        for (sx = [-40, 40]) {
            translate([sx, r_out - 10, 28.0])
                rotate([-90, 0, 0])
                    cylinder(d=3.4, h=20);
        }
    }

    // Internal square 140mm fan pocket walls
    translate([0, 0, deck_t - 0.1])
    difference() {
        translate([-(fan_w/2 + 2.2), -(fan_w/2 + 2.2), 0])
            cube([fan_w + 4.4, fan_w + 4.4, fan_top - deck_t + 0.1]);
        translate([-fan_w/2, -fan_w/2, -0.5])
            cube([fan_w, fan_w, fan_top + 1]);
        translate([-30, fan_w/2 - 1, 18])
            cube([14, 5, 12]);
    }

    // 4 Full-height radial gussets supporting the filter rim
    for (a = [0 : 90 : 270]) {
        rotate([0, 0, a])
            translate([fan_w/2 + 2.0, -1.2, deck_t - 0.1])
                cube([filter_socket_d/2 - (fan_w/2 + 2.0) + 0.5, 2.4, fan_top - deck_t + 0.1]);
    }
}

// =========================================================================
// PART 3: FULL 360-DEG HORN-FINNED TOP CROWN (Prints upright, 0 supports)
// =========================================================================
// =========================================================================
// PART 3: FULL 360-DEG HORN-FINNED TOP CROWN (Tapered Snug Friction Fit)
// =========================================================================
// =========================================================================
// PART 3: FULL 360-DEG HORN-FINNED TOP CROWN (Tapered Fit, Open-Ring Top)
// =========================================================================
module top_crown() {
    r_bot      = shell_od / 2;
    r_top      = crown_top_d / 2;
    grip_entry = filter_od + 1.4; // 201.4 mm: easy lead-in over filter rim
    grip_tight = filter_od - 0.2; // 199.8 mm: gentle 360-deg wedge grip (no glue)

    difference() {
        union() {
            cylinder(d1=shell_od, d2=crown_top_d, h=tc_h);
            for (i = [0 : fin_count - 1]) {
                rotate([0, 0, i * (360 / fin_count)])
                    rotate([90, 0, 0])
                        linear_extrude(height=fin_w, center=true)
                            polygon(points=[
                                [r_bot - 1.5,           2.0],
                                [r_bot + 1.0,           4.5],
                                [r_top + fin_out*0.6,  14.0],
                                [r_top + fin_out,      tc_h + 1.5],
                                [r_top + fin_out - 2.0, tc_h + fin_rise],
                                [r_top + 3.0,          tc_h + fin_rise],
                                [r_top - 1.5,          tc_h - 0.5],
                                [r_bot - 1.5,           8.0]
                            ]);
            }
        }

        // Tapered friction-grip socket (slides on easily, locks snugly at top)
        translate([0, 0, -0.1])
            cylinder(d1=grip_entry, d2=grip_tight, h=12.1);

        // 45-deg internal stop shelf (seats crown evenly on filter rim, 0 supports)
        translate([0, 0, 11.9])
            cylinder(d1=grip_tight, d2=grip_tight - 6.0, h=3.2);

        // Smooth inner wall above the stop shelf (no empty lid ledge)
        translate([0, 0, 15.0])
            cylinder(d=grip_tight - 6.0, h=tc_h);
    }
}

// =========================================================================
// PART 4: SOLID AIRTIGHT TOP SEAL DISC (Prints flat, ~25g)
// =========================================================================
module top_seal_disc() {
    cylinder(d=filter_socket_d + 1.2, h=2.0);
}

// =========================================================================
// PART 5: FLUSH ACTIVELY-COOLED ELECTRONICS POD (Prints flat on back)
// =========================================================================
module electronics_pod() {
    difference() {
        cube([pod_outer_x, pod_outer_y, pod_outer_z]);

        // Inner cavity
        translate([pod_wall, pod_wall, pod_floor])
            cube([pod_inner_x, pod_inner_y, pod_inner_z + 1]);

        // 1. PMS7003T Outer Air-Venting Cutout (Left Wall, X = 0, opens into channel)
        translate([-1, pod_wall + 26.0, pod_floor + 2.0])
            cube([pod_wall + 2, 16.0, 14.0]);

        // 2. USB-C Port Cutout (Right Wall, Bottom-Right PD Trigger)
        translate([pod_outer_x - pod_wall - 1, pod_wall + 5.5, pod_floor + 4.5])
            cube([pod_wall + 2, 13.0, pod_inner_z]);

        // 3. Micro-USB Port Cutout (Right Wall, lowered for upside-down ESP32)
        translate([pod_outer_x - pod_wall - 1, pod_wall + 35.0, pod_floor + 2.0])
            cube([pod_wall + 2, 12.0, pod_inner_z]);

        // 4. Cooling Exhaust Louvers (Right Wall, Top & Mid)
        for (y = [26, 56, 63, 70]) {
            translate([pod_outer_x - pod_wall - 1, pod_wall + y, pod_floor + 6.0])
                cube([pod_wall + 2, 3.5, 14.0]);
        }

        // 5. Rear Active Cooling Intake Louvers (stays below Y=23.4 PMS baffle)
        for (y = [6, 14]) {
            translate([44, y, -1])
                cube([52, 4.0, pod_floor + 2]);
        }

        // 6. Rear Fan-Wire Entry Hole (aligns with fan_housing wire tunnel)
        translate([78, 65, -1])
            cube([14, 12, pod_floor + 2]);

        // 7. 4x M3 Countersunk Mounting Holes (aligns with exhaust_base & fan_housing)
        for (mx = [22, 102], my = [12, 71.5]) {
            translate([mx, my, -0.5]) {
                cylinder(d=3.4, h=pod_floor + 1);
                translate([0, 0, pod_floor - 1.4])
                    cylinder(d1=3.4, d2=6.4, h=1.8);
            }
        }
    }

    // --- Internal Baffles & Standoff Rails ---
    translate([pod_wall, pod_wall, pod_floor]) {
        // Sealed Thermal & Airflow Baffle (clears 2.2mm lid alignment lip)
        difference() {
            union() {
                translate([0, 23.4, 0])
                    cube([pms_x + pod_div_t, pod_div_t, pod_inner_z - 2.5]);
                translate([pms_x, 23.4, 0])
                    cube([pod_div_t, pod_inner_y - 23.4, pod_inner_z - 2.5]);
            }
            // Wire pass-through notch aligned with the 5-pin Dupont header channel
            translate([pms_x - 1, 26.0, 3.0])
                cube([pod_div_t + 2, 14.0, 12.0]);
        }

        // Low divider between MINI560 (left) and Fuse/PD (right)
        translate([66.0, 0, 0]) cube([1.4, 23.4, 6.0]);

        // PMS7003T Support Feet (Pinned Top-Right of Bay: X = 16..64, Y = 42..79)
        // Bottom-left foot removed; center foot added
        translate([18, 73, 0])   cube([4, 4, 2.0]); // Top-left foot
        translate([58, 73, 0])   cube([4, 4, 2.0]); // Top-right foot
        translate([58, 44, 0])   cube([4, 4, 2.0]); // Bottom-right foot
        translate([38, 58.5, 0]) cube([4, 4, 2.0]); // Center foot

        // MINI560 Pro Standoff Rails (Bottom-Left, 3mm lift for cooling underneath)
        translate([10, 3.0, 0])  cube([buck_x, 2.4, 3.0]);
        translate([10, 17.5, 0]) cube([buck_x, 2.4, 3.0]);

        // PD Trigger Standoff Rails (Bottom-Right, 3.5mm lift)
        translate([86, 2.0, 0])  cube([pd_x, 2.4, 3.5]);
        translate([86, 20.0, 0]) cube([pd_x, 2.4, 3.5]);

        // ESP32 Upside-Down Rails (18.6mm inner gap clears Wi-Fi shield, 4.5mm height)
        translate([68, 29.5, 0]) cube([esp_x, 2.2, 4.5]);
        translate([68, 50.3, 0]) cube([esp_x, 2.2, 4.5]);
    }
}

// Raised flush-bottom lid parameters
lid_extra_h = 8.0;  // Extra internal wire headroom (mm)
skirt_t     = 2.0;  // Outer skirt wall thickness
skirt_drop  = 3.5;  // Overlap down outside of electronics_pod
snug_tol    = 0.18; // Tighter fit for vertical mounting (vs 0.35 loose slip-fit)
rib_r       = 0.28; // Friction rib radius (gives ~0.10mm gentle interference per side)

// =========================================================================
// PART 6: SNUG FLUSH-BOTTOM SHOEBOX MAIN LID (+8mm Headroom, 0 Supports)
// =========================================================================
module pod_main_lid() {
    hatch_x = 54.0;
    hatch_y = 26.0;

    off     = skirt_t + snug_tol;          // 2.18 mm outside Left/Top/Right walls
    outer_x = pod_outer_x + 2 * off;       // 128.36 mm
    outer_y = pod_outer_y + off;           // 86.18 mm (Bottom edge flush at Y = 0)
    sock_x  = pod_outer_x + 2 * snug_tol;  // 124.36 mm
    lid_h   = pod_lid_t + lid_extra_h;     // 10.0 mm
    total_h = lid_h + skirt_drop;          // 13.5 mm

    union() {
        difference() {
            // 1. Outer shell (flush at Y = 0, wraps Left, Top, Right)
            translate([-off, 0, 0])
                cube([outer_x, outer_y, total_h]);

            // 2. Hollow wire headroom (full 120 x 80 mm internal cavity)
            translate([pod_wall, pod_wall, pod_lid_t])
                cube([pod_inner_x, pod_inner_y, lid_extra_h - 2.4]);

            // 3. 45-deg support-free stop ledge
            hull() {
                translate([pod_wall, pod_wall, lid_h - 2.45])
                    cube([pod_inner_x, pod_inner_y, 0.1]);
                translate([-snug_tol, pod_wall, lid_h - 0.05])
                    cube([sock_x, pod_outer_y - pod_wall + snug_tol, 0.1]);
            }

            // 4. Outer shoebox socket (Left, Top, Right skirts; bottom flat at Z = lid_h)
            translate([-snug_tol, -1, lid_h - 0.1])
                cube([sock_x, pod_outer_y + snug_tol + 1, skirt_drop + 1.1]);

            // 5. Cut out Bottom-Right Window for PD + 3A Fuse Service Hatch
            translate([pod_outer_x - hatch_x, -1, -1])
                cube([hatch_x + off + 2, hatch_y + 1, total_h + 3]);
        }

        // Rounded friction ribs on solid wall sections (clears Micro-USB at Y=37..49)
        for (ry = [18, 65])
            translate([-snug_tol, ry, lid_h + 0.4])
                cylinder(r=rib_r, h=skirt_drop - 0.8, $fn=16); // Left skirt
        for (ry = [31.5, 65])
            translate([pod_outer_x + snug_tol, ry, lid_h + 0.4])
                cylinder(r=rib_r, h=skirt_drop - 0.8, $fn=16); // Right skirt
        for (rx = [30, 94])
            translate([rx, pod_outer_y + snug_tol, lid_h + 0.4])
                cylinder(r=rib_r, h=skirt_drop - 0.8, $fn=16); // Top skirt
    }
}

// =========================================================================
// PART 7: SNUG FLUSH-BOTTOM SERVICE HATCH (Pinch-Grip Right Wall + Bottom Tab)
// =========================================================================
module pod_service_hatch() {
    hatch_x  = 54.0;
    hatch_y  = 26.0;

    off      = skirt_t + snug_tol;
    lid_h    = pod_lid_t + lid_extra_h;
    total_h  = lid_h + skirt_drop;

    hx_start = pod_outer_x - hatch_x + snug_tol;
    hy_end   = hatch_y - snug_tol;

    union() {
        difference() {
            // 1. Outer hatch shell (flush at Y = 0, wraps Right outside wall)
            translate([hx_start, 0, 0])
                cube([hatch_x - snug_tol + off, hy_end, total_h]);

            // 2. Hollow wire headroom
            translate([hx_start + 2.0, pod_wall, pod_lid_t])
                cube([pod_outer_x - pod_wall - (hx_start + 2.0), hy_end - 2.0 - pod_wall, lid_extra_h - 2.4]);

            // 3. 45-deg support-free transition on Right wall
            hull() {
                translate([hx_start + 2.0, pod_wall, lid_h - 2.45])
                    cube([pod_outer_x - pod_wall - (hx_start + 2.0), hy_end - 2.0 - pod_wall, 0.1]);
                translate([hx_start + 2.0, pod_wall, lid_h - 0.05])
                    cube([pod_outer_x + snug_tol - (hx_start + 2.0), hy_end - 2.0 - pod_wall, 0.1]);
            }

            // 4. Trim top/left/bottom cleanly at Z = lid_h, leaving Right outer skirt
            translate([hx_start - 1, -1, lid_h - 0.1])
                cube([pod_outer_x + snug_tol - (hx_start - 1), hy_end + 2, skirt_drop + 1.1]);

            // 5. Fingernail pry notch on right outer skirt
            translate([pod_outer_x + off - 1.5, 4.0, total_h - 1.5])
                cube([2.0, 8.0, 2.0]);
        }

        // Right-wall friction ribs (above & below USB-C cutout at Y=7.5..20.5)
        for (ry = [4.5, 23.0])
            translate([pod_outer_x + snug_tol, ry, lid_h + 0.4])
                cylinder(r=rib_r, h=skirt_drop - 0.8, $fn=16);

        // Opposing inner pinch tabs on Right wall (forms a clip around the 2mm wall)
        translate([pod_outer_x - pod_wall - snug_tol - 1.6, 2.5, lid_h - 0.1])
            cube([1.6, 4.5, 3.2]);
        translate([pod_outer_x - pod_wall - snug_tol - 1.6, 21.0, lid_h - 0.1])
            cube([1.6, 4.2, 3.2]);

        // Snug inner alignment tab along bottom wall
        translate([hx_start + 12.0, pod_wall + snug_tol, lid_h - 0.1])
            cube([28.0, 1.6, 3.2]);
    }
}

// =========================================================================
// PART 8: OPTIONAL INTERLOCKING NET CAGE HALF (Print 2x, 5mm Outer Brim)
// =========================================================================
module net_cage_half() {
    cage_id   = filter_od + 2.0;        // 202.0 mm
    strand_t  = 2.6;
    cage_od   = cage_id + 2 * strand_t; // 207.2 mm
    half_h    = (filter_h - 24.0) / 2;  // 133.0 mm per half
    strands   = 12;
    ring_h    = 4.0;
    lip_h     = 3.0;
    lip_tol   = 0.35;

    difference() {
        cylinder(d=cage_od, h=ring_h, $fn=96);
        translate([0, 0, -0.5])
            cylinder(d=cage_id, h=ring_h + 1, $fn=96);
    }

    translate([0, 0, half_h - ring_h])
        difference() {
            cylinder(d=cage_od, h=ring_h, $fn=96);
            translate([0, 0, -0.5])
                cylinder(d=cage_id, h=ring_h + 1, $fn=96);
        }

    translate([0, 0, half_h])
        difference() {
            cylinder(d=cage_id + strand_t - lip_tol, h=lip_h, $fn=96);
            translate([0, 0, -0.5])
                cylinder(d=cage_id, h=lip_h + 1, $fn=96);
        }

    translate([0, 0, ring_h - 0.5])
        for (dir = [-1, 1]) {
            linear_extrude(height=half_h - 2*ring_h + 1.0, twist=dir * 65, slices=36)
                for (i = [0 : strands - 1]) {
                    rotate([0, 0, i * (360 / strands)])
                        translate([cage_id/2 + strand_t/2, 0, 0])
                            square([strand_t, strand_t], center=true);
                }
        }
}