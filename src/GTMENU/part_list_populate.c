/* Fills the car list with the parts of one parts-database table that fit the
   current garage car. */
#include "car_list.h"
#include "carinf_db.h"
#include "garage_car.h"
#include "part_type.h"

extern char g_gtmenu_car_list_primary[];
void item_list_append(void *, struct CarListItem *);
struct CarListItem *item_list_alloc_node(void);
GarageCar *garage_get_car(int);
int garage_get_current_car(void);

#if defined(VERSION_US) || defined(VERSION_EU)
#define PART_VAR_TAIL_EXTRA 0
#else
#define PART_VAR_TAIL_EXTRA 4
#endif

typedef struct {
    unsigned char before_car_id[14];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowRacingMod;

typedef struct {
    unsigned char before_stage[3];
    unsigned char stage;
    unsigned short car_id;
    unsigned char tail[18];
} PartRowBrakes;

typedef struct {
    unsigned char before_car_id[54];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowSuspension;

typedef struct {
    unsigned char lead;
    unsigned char stage;
    unsigned char between_stage_and_car_id[48];
    unsigned short car_id;
    unsigned char tail[16 + PART_VAR_TAIL_EXTRA];
} PartRowTransmission;

typedef struct {
    unsigned char before_car_id[6];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[15 + PART_VAR_TAIL_EXTRA];
} PartRowClutch;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[17 + PART_VAR_TAIL_EXTRA];
} PartRowMuffler;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowEngineAux;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char tail[14];
} PartRowEngineStep;

typedef struct {
    unsigned char before_car_id[16];
    unsigned short car_id;
    unsigned char after_car_id;
    unsigned char stage;
    unsigned char tail[16];
} PartRowNaTuning;

typedef struct {
    unsigned char before_car_id[26];
    unsigned short car_id;
    unsigned char between_car_id_and_stage[15];
    unsigned char stage;
    unsigned char tail[12 + PART_VAR_TAIL_EXTRA];
} PartRowTurbine;

typedef struct {
    unsigned char before_car_id[2];
    unsigned short car_id;
    unsigned char tail[16];
} PartRowWeightRed;

typedef struct {
    unsigned char before_car_id[4];
    unsigned short car_id;
    unsigned char stage;
    unsigned char tail[13 + PART_VAR_TAIL_EXTRA];
} PartRowCompact;

static __inline__ int part_fits_car(int part_type, void *base, int i, short car_id)
{
    char match = 0;

    switch (part_type) {
    case PART_RACING_MODIFICATION: {
        PartRowRacingMod *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_BRAKES: {
        PartRowBrakes *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_SUSPENSION: {
        PartRowSuspension *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_TRANSMISSION: {
        PartRowTransmission *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_CLUTCH: {
        PartRowClutch *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_MUFFLER: {
        PartRowMuffler *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_ROM_TUNING: {
        PartRowEngineAux *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_PORT_POLISH: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_INTERCOOLER: {
        PartRowEngineAux *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_ENGINE_BALANCE: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_NA_TUNING: {
        PartRowNaTuning *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_TURBINE: {
        PartRowTurbine *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_WEIGHT_REDUCTION: {
        PartRowWeightRed *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_DISPLACEMENT_INCREASE: {
        PartRowEngineStep *rows = base;
        if (rows[i].car_id == car_id) {
            match = 1;
        }
        break;
    }
    case PART_FLYWHEEL:
    case PART_DRIVE_SHAFT:
    case PART_FRONT_STABILIZER:
    case PART_REAR_STABILIZER:
    case PART_TIRES: {
        PartRowCompact *rows = base;
        if (rows[i].car_id == car_id && rows[i].stage != 0xff) {
            match = 1;
        }
        break;
    }
    case PART_BRAKE_CONTROLLER:
    case PART_COMPRESSION:
        break;
    }
    return match;
}

void part_list_populate(signed char unused0, signed char unused1, int part_type)
{
    CarinfTable *hdr;
    void *base;
    short car_id;
    int i;

    hdr = (CarinfTable *)car_db_get_table(part_type);
    base = hdr + 1;
    if (garage_get_current_car() < 0) {
        return;
    }

    car_id = (garage_get_car(garage_get_current_car())->code & 0xfff) + 1;
    for (i = 0; i < hdr->count; i++) {
        if (part_fits_car(part_type, base, i, car_id) != 0) {
            struct CarListItem *item = item_list_alloc_node();
            item->kind = 1;
            item->list_type = part_type;
            switch (part_type) {
            case PART_RACING_MODIFICATION:
                item->entry.part = (unsigned char *)((PartRowRacingMod *)base + i);
                break;
            case PART_BRAKES:
                item->entry.part = (unsigned char *)((PartRowBrakes *)base + i);
                break;
            case PART_SUSPENSION:
                item->entry.part = (unsigned char *)((PartRowSuspension *)base + i);
                break;
            case PART_TRANSMISSION:
                item->entry.part = (unsigned char *)((PartRowTransmission *)base + i);
                break;
            case PART_CLUTCH:
                item->entry.part = (unsigned char *)((PartRowClutch *)base + i);
                break;
            case PART_MUFFLER:
                item->entry.part = (unsigned char *)((PartRowMuffler *)base + i);
                break;
            case PART_ROM_TUNING:
                item->entry.part = (unsigned char *)((PartRowEngineAux *)base + i);
                break;
            case PART_PORT_POLISH:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_INTERCOOLER:
                item->entry.part = (unsigned char *)((PartRowEngineAux *)base + i);
                break;
            case PART_ENGINE_BALANCE:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_NA_TUNING:
                item->entry.part = (unsigned char *)((PartRowNaTuning *)base + i);
                break;
            case PART_TURBINE:
                item->entry.part = (unsigned char *)((PartRowTurbine *)base + i);
                break;
            case PART_WEIGHT_REDUCTION:
                item->entry.part = (unsigned char *)((PartRowWeightRed *)base + i);
                break;
            case PART_DISPLACEMENT_INCREASE:
                item->entry.part = (unsigned char *)((PartRowEngineStep *)base + i);
                break;
            case PART_FLYWHEEL:
            case PART_DRIVE_SHAFT:
            case PART_FRONT_STABILIZER:
            case PART_REAR_STABILIZER:
            case PART_TIRES:
                item->entry.part = (unsigned char *)((PartRowCompact *)base + i);
                break;
            case PART_BRAKE_CONTROLLER:
            case PART_COMPRESSION:
                break;
            }
            item->index = i;
            item_list_append(g_gtmenu_car_list_primary, item);
        }
    }
}
