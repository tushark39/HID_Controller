#ifndef USB_DESCRIPTORS_H_
#define USB_DESCRIPTORS_H_

#include "tusb.h"

// Interface numbers
enum {
    ITF_NUM_HID = 0,
    ITF_NUM_TOTAL
};

// Endpoint numbers
#define EPNUM_HID   0x81

#endif /* USB_DESCRIPTORS_H_ */
