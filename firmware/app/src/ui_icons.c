#include "app/ui_icons.h"

#define SZ 28
#define LW 2

/* Each icon is one or more polylines in a 0..28 coordinate box. Points are static because
 * lv_line_set_points keeps the pointer. Dots are drawn as small filled circles. */

typedef struct { const lv_point_precise_t *p; uint8_t n; } poly_t;

/* --- point data ------------------------------------------------------------ */
static const lv_point_precise_t sub_base[] = {{8,24},{14,19},{20,24}};
static const lv_point_precise_t sub_mast[] = {{14,19},{14,5}};
static const lv_point_precise_t sub_w1[]   = {{17,8},{20,11},{17,15}};
static const lv_point_precise_t sub_w2[]   = {{20,6},{25,11},{20,17}};

static const lv_point_precise_t lora_c1[]  = {{10,18},{14,14},{18,18}};
static const lv_point_precise_t lora_c2[]  = {{6,21},{14,13},{22,21}};

static const lv_point_precise_t nfc_a1[]   = {{12,7},{18,14},{12,21}};
static const lv_point_precise_t nfc_a2[]   = {{16,5},{23,14},{16,23}};

static const lv_point_precise_t w24_c1[]   = {{11,16},{14,13},{17,16}};
static const lv_point_precise_t w24_c2[]   = {{8,19},{14,13},{20,19}};
static const lv_point_precise_t w24_c3[]   = {{5,22},{14,13},{23,22}};

static const lv_point_precise_t ir_bulb[]  = {{14,9},{19,14},{14,19},{9,14},{14,9}};
static const lv_point_precise_t ir_r1[]    = {{21,7},{24,4}};
static const lv_point_precise_t ir_r2[]    = {{22,14},{26,14}};
static const lv_point_precise_t ir_r3[]    = {{21,21},{24,24}};

static const lv_point_precise_t sd_body[]  = {{10,24},{10,9},{15,4},{22,4},{22,24},{10,24}};
static const lv_point_precise_t sd_p1[]    = {{13,4},{13,8}};
static const lv_point_precise_t sd_p2[]    = {{16,4},{16,8}};
static const lv_point_precise_t sd_p3[]    = {{19,4},{19,8}};

static const lv_point_precise_t gp_rail1[] = {{7,11},{21,11}};
static const lv_point_precise_t gp_rail2[] = {{7,17},{21,17}};
static const lv_point_precise_t gp_pa[]    = {{9,11},{9,8}};
static const lv_point_precise_t gp_pb[]    = {{14,11},{14,8}};
static const lv_point_precise_t gp_pc[]    = {{19,11},{19,8}};
static const lv_point_precise_t gp_pd[]    = {{9,17},{9,20}};
static const lv_point_precise_t gp_pe[]    = {{14,17},{14,20}};
static const lv_point_precise_t gp_pf[]    = {{19,17},{19,20}};

/* deauth = wifi (w24) + a slash, slash added separately in armed colour */
static const lv_point_precise_t slash[]    = {{5,23},{23,5}};

static const lv_point_precise_t gear[]     = {{11,5},{17,5},{21,9},{21,15},{17,19},{11,19},{7,15},{7,9},{11,5}};

static const lv_point_precise_t ab_ring[]  = {{14,4},{21,8},{21,16},{14,20},{7,16},{7,8},{14,4}};
static const lv_point_precise_t ab_stem[]  = {{14,11},{14,16}};

#define P(a) { a, (uint8_t)(sizeof(a)/sizeof(a[0])) }

static void add_poly(lv_obj_t *parent, const poly_t *pl, lv_color_t c)
{
    lv_obj_t *l = lv_line_create(parent);
    lv_line_set_points(l, pl->p, pl->n);
    lv_obj_set_style_line_color(l, c, 0);
    lv_obj_set_style_line_width(l, LW, 0);
    lv_obj_set_style_line_rounded(l, true, 0);
    lv_obj_set_pos(l, 0, 0);
}

static void add_dot(lv_obj_t *parent, int x, int y, lv_color_t c)
{
    lv_obj_t *d = lv_obj_create(parent);
    lv_obj_remove_style_all(d);
    lv_obj_set_size(d, 4, 4);
    lv_obj_set_pos(d, x - 2, y - 2);
    lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(d, c, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
}

lv_obj_t *ui_icon_create(lv_obj_t *parent, ui_icon_t icon, lv_color_t color)
{
    lv_obj_t *box = lv_obj_create(parent);
    lv_obj_remove_style_all(box);
    lv_obj_set_size(box, SZ, SZ);
    lv_obj_clear_flag(box, LV_OBJ_FLAG_SCROLLABLE);

    switch (icon) {
        case ICON_SUBGHZ: {
            poly_t a[] = { P(sub_base), P(sub_mast), P(sub_w1), P(sub_w2) };
            for (int i = 0; i < 4; i++) add_poly(box, &a[i], color);
            break; }
        case ICON_LORA: {
            poly_t a[] = { P(lora_c1), P(lora_c2) };
            for (int i = 0; i < 2; i++) add_poly(box, &a[i], color);
            add_dot(box, 14, 23, color);
            break; }
        case ICON_NFC: {
            poly_t a[] = { P(nfc_a1), P(nfc_a2) };
            for (int i = 0; i < 2; i++) add_poly(box, &a[i], color);
            add_dot(box, 9, 14, color);
            break; }
        case ICON_WIFI24: {
            poly_t a[] = { P(w24_c1), P(w24_c2), P(w24_c3) };
            for (int i = 0; i < 3; i++) add_poly(box, &a[i], color);
            add_dot(box, 14, 23, color);
            break; }
        case ICON_IR: {
            poly_t a[] = { P(ir_bulb), P(ir_r1), P(ir_r2), P(ir_r3) };
            for (int i = 0; i < 4; i++) add_poly(box, &a[i], color);
            break; }
        case ICON_SD: {
            poly_t a[] = { P(sd_body), P(sd_p1), P(sd_p2), P(sd_p3) };
            for (int i = 0; i < 4; i++) add_poly(box, &a[i], color);
            break; }
        case ICON_GPIO: {
            poly_t a[] = { P(gp_rail1), P(gp_rail2), P(gp_pa), P(gp_pb),
                           P(gp_pc), P(gp_pd), P(gp_pe), P(gp_pf) };
            for (int i = 0; i < 8; i++) add_poly(box, &a[i], color);
            break; }
        case ICON_DEAUTH: {
            poly_t a[] = { P(w24_c1), P(w24_c2), P(w24_c3) };
            for (int i = 0; i < 3; i++) add_poly(box, &a[i], color);
            add_dot(box, 14, 23, color);
            poly_t s = P(slash);
            add_poly(box, &s, color); /* slash in the same armed accent */
            break; }
        case ICON_SETTINGS: {
            poly_t g = P(gear);
            add_poly(box, &g, color);
            add_dot(box, 14, 12, color);
            break; }
        case ICON_ABOUT: {
            poly_t r = P(ab_ring), s = P(ab_stem);
            add_poly(box, &r, color);
            add_poly(box, &s, color);
            add_dot(box, 14, 8, color);
            break; }
    }
    return box;
}
