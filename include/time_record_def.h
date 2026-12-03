#ifndef TIME_RECORD_DEF_H
#define TIME_RECORD_DEF_H

/* One best time: the holder's name, the time in ms (0: no record) and the car's id.
 * Each course's 180-byte ranking block holds the best lap, then eight best totals by ascending time. */
struct TimeRecord {
    char name[4];
    unsigned int time;
    unsigned short car;
    char tail_reserved[10];
};

#endif /* TIME_RECORD_DEF_H */
