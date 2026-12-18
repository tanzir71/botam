/* SPDX-License-Identifier: Apache-2.0
 * Botam port contract, version 1. FROZEN.
 *
 * This is all a phone maker has to fill in. Start from ports/template/ and run
 * tests/port/ against your version. docs/12-maker-guide.md explains each step.
 * Your port may stay private. The core and the data stay open.
 *
 * The core is single threaded C11 and knows nothing about any chip or RTOS. A port
 * fills in one bt_port table and posts events. Nothing else crosses this line.
 * Change it only through the process in CONTRIBUTING.md.
 *
 * Rules
 *  - Strings are UTF-8 and NUL terminated. Numbers are in the phone's own form.
 *  - A function returns 0 for accepted, or a negative bt_err. "Accepted" means the
 *    request was taken; the outcome arrives later as an event.
 *  - If a capability bit is off, its function pointers may be NULL and the core
 *    hides the feature. The core never calls a NULL pointer.
 *  - The port copies any buffer it needs to keep. The core does the same.
 *  - Set bt_port.struct_size to sizeof(bt_port). Within version 1, a later release
 *    may add a new group at the end of bt_port or a new value at the end of an enum.
 *    Structs that exist today do not change, so an older port keeps working.
 */
#ifndef BOTAM_PORT_H
#define BOTAM_PORT_H
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

#define BT_PORT_ABI 1u
#define BT_MAX_NUMBER 32
#define BT_MAX_USSD 512   /* bytes of UTF-8; one USSD page is at most 182 GSM characters */

typedef enum { BT_OK = 0, BT_E_BUSY = -1, BT_E_UNSUPPORTED = -2, BT_E_INVALID = -3,
               BT_E_NO_NETWORK = -4, BT_E_DENIED = -5, BT_E_IO = -6, BT_E_NOMEM = -7,
               BT_E_NOT_FOUND = -8 } bt_err;

/* ---- capabilities ------------------------------------------------------- */
enum {
  BT_CAP_CALL        = 1u << 0,
  BT_CAP_CALL_SCREEN = 1u << 1,  /* port can hold a call silent until bt_tel.allow */
  BT_CAP_SMS         = 1u << 2,
  BT_CAP_USSD        = 1u << 3,  /* one request, one answer */
  BT_CAP_USSD_MENU   = 1u << 4,  /* the session stays open and can be answered */
  BT_CAP_CELL_ALERT  = 1u << 5,
  BT_CAP_WAKE_ALARM  = 1u << 6,  /* wakes the phone from sleep at an exact time */
  BT_CAP_FM          = 1u << 7,
  BT_CAP_TORCH       = 1u << 8,
  BT_CAP_VIBRATE     = 1u << 9,
  BT_CAP_NET         = 1u << 10, /* TLS byte stream, used by Lens and weather */
  BT_CAP_HOTSPOT     = 1u << 11,
  BT_CAP_CAMERA_QR   = 1u << 12,
  BT_CAP_TTS         = 1u << 13, /* speech engine; without it the core plays clips */
  BT_CAP_LOCATION    = 1u << 14
};

/* ---- keys --------------------------------------------------------------- */
typedef enum {
  BT_KEY_0 = '0', BT_KEY_1 = '1', BT_KEY_2 = '2', BT_KEY_3 = '3', BT_KEY_4 = '4',
  BT_KEY_5 = '5', BT_KEY_6 = '6', BT_KEY_7 = '7', BT_KEY_8 = '8', BT_KEY_9 = '9',
  BT_KEY_STAR = '*', BT_KEY_HASH = '#',
  BT_KEY_UP = 0x100, BT_KEY_DOWN, BT_KEY_LEFT, BT_KEY_RIGHT, BT_KEY_CENTRE,
  BT_KEY_SOFT_LEFT, BT_KEY_SOFT_RIGHT, BT_KEY_CALL, BT_KEY_END,
  BT_KEY_VOL_UP, BT_KEY_VOL_DOWN, BT_KEY_FLIP_OPEN, BT_KEY_FLIP_CLOSE,
  BT_KEY_SOS, BT_KEY_TORCH, BT_KEY_CAMERA   /* only if the phone has them */
} bt_key;
/* Needed: 0 to 9, *, #, up, down, centre, both softkeys, call, end. The rest are
 * optional. Values 'a' to 'z' are reserved for letter keyboards. */

/* The port sends only DOWN and UP, already debounced. The core works out repeats
 * and holds itself, so hold times are the same on every phone. */
typedef enum { BT_KEY_ACTION_DOWN = 0, BT_KEY_ACTION_UP = 1 } bt_key_action;

/* ---- events, port to core ----------------------------------------------- */
typedef enum {
  BT_EV_KEY = 1, BT_EV_CALL, BT_EV_SMS_IN, BT_EV_SMS_SENT, BT_EV_USSD,
  BT_EV_CELL_ALERT, BT_EV_ALARM, BT_EV_SIM, BT_EV_POWER, BT_EV_NET,
  BT_EV_STREAM, BT_EV_AUDIO_DONE, BT_EV_LOW_MEMORY, BT_EV_LOCATION
} bt_event_type;

typedef enum { BT_CALL_INCOMING = 1, BT_CALL_DIALING, BT_CALL_RINGING_OUT, BT_CALL_ACTIVE,
               BT_CALL_HELD, BT_CALL_ENDED } bt_call_state;

typedef enum { BT_USSD_FINAL = 1,     /* text shown, session closed by the network */
               BT_USSD_NEEDS_REPLY,   /* text shown, network waits for an answer */
               BT_USSD_FAILED, BT_USSD_TIMED_OUT, BT_USSD_ABORTED } bt_ussd_kind;

typedef enum { BT_STREAM_OPEN = 1, BT_STREAM_DATA, BT_STREAM_CLOSED, BT_STREAM_ERROR } bt_stream_state;

typedef struct {
  bt_event_type type;
  uint64_t at_ms;                    /* monotonic */
  union {
    struct { bt_key key; bt_key_action action; } key;
    struct { uint32_t id; bt_call_state state; uint8_t sim; uint8_t emergency;
             const char *number;     /* "" when the caller hides it */ } call;
    struct { uint8_t sim; const char *from; const char *text; int64_t sent_unix; } sms;
    struct { uint32_t token; bt_err result; } sms_sent;
    struct { uint8_t sim; bt_ussd_kind kind; const char *text; } ussd;
    struct { uint16_t channel; uint16_t serial; const char *lang; const char *text; } alert;
    struct { uint32_t id; } alarm;
    struct { uint8_t sim; uint8_t present; uint8_t bars; uint8_t lte; uint8_t volte;
             const char *operator_name; } sim;
    struct { uint8_t percent; uint8_t charging; } power;
    struct { uint8_t online; uint8_t wifi; } net;
    struct { uint32_t id; bt_stream_state state; const uint8_t *data; size_t len; } stream;
    struct { uint32_t token; } audio;
    struct { int32_t lat_e6; int32_t lon_e6; uint32_t accuracy_m; } location;
  } u;
} bt_event;

/* ---- services, core to port --------------------------------------------- */
typedef struct {
  uint64_t (*now_ms)(void *ctx);                       /* monotonic, counts during sleep */
  int64_t  (*unix_time)(void *ctx);                    /* UTC seconds, 0 if unknown */
  int32_t  (*utc_offset_s)(void *ctx);
  int (*alarm_set)(void *ctx, uint32_t id, int64_t unix_utc);   /* replaces the same id */
  int (*alarm_clear)(void *ctx, uint32_t id);
  void (*log)(void *ctx, int level, const char *msg);  /* never numbers, names, text or PINs */
  int (*power_off)(void *ctx);
} bt_sys;

typedef struct {
  /* RGB565, native endian, stride in pixels. Blocks until the buffer can be reused.
   * Byte swapping, rotation and panel offsets are the port's job. */
  int (*flush)(void *ctx, int x, int y, int w, int h, const uint16_t *px, int stride);
  int (*backlight)(void *ctx, uint8_t percent);
} bt_display;

typedef struct {
  /* Small values: settings, drafts. Writes survive power loss once they return. */
  /* kv_get: BT_E_NOT_FOUND if absent. If cap is too small, BT_E_NOMEM and the size in *len. */
  int (*kv_get)(void *ctx, const char *key, void *buf, size_t cap, size_t *len);
  int (*kv_set)(void *ctx, const char *key, const void *buf, size_t len);
  int (*kv_del)(void *ctx, const char *key);
  /* Files live under a private root. Paths use '/'. Refuse ".." with BT_E_INVALID.
   * read past the end gives BT_OK and *len 0. A missing file gives BT_E_NOT_FOUND. */
  int (*read)(void *ctx, const char *path, size_t off, void *buf, size_t cap, size_t *len);
  int (*append)(void *ctx, const char *path, const void *buf, size_t len);
  int (*replace)(void *ctx, const char *path, const void *buf, size_t len); /* atomic */
  int (*remove)(void *ctx, const char *path);
  int (*list)(void *ctx, const char *dir, void (*each)(void *arg, const char *name, size_t size), void *arg);
} bt_store;

typedef enum { BT_ROUTE_EARPIECE = 0, BT_ROUTE_SPEAKER, BT_ROUTE_HEADSET, BT_ROUTE_BLUETOOTH } bt_route;

typedef struct {
  /* Emergency numbers go to the platform's own path, with or without a SIM. */
  int (*dial)(void *ctx, uint8_t sim, const char *number);
  int (*allow)(void *ctx, uint32_t call);              /* let a held incoming call ring */
  int (*silence)(void *ctx, uint32_t call);
  int (*answer)(void *ctx, uint32_t call);
  int (*hangup)(void *ctx, uint32_t call);             /* also rejects */
  int (*dtmf)(void *ctx, uint32_t call, char digit);
  int (*mute)(void *ctx, int on);
  int (*route)(void *ctx, bt_route r);
  int (*is_emergency)(void *ctx, const char *number);  /* 1, 0, or bt_err */
} bt_tel;

typedef struct { int (*send)(void *ctx, uint8_t sim, const char *to, const char *text, uint32_t token); } bt_sms;

enum { BT_USSD_SECRET = 1u };  /* the port must not log or keep this reply */
typedef struct {
  int (*start)(void *ctx, uint8_t sim, const char *code);
  int (*reply)(void *ctx, uint8_t sim, const char *text, uint32_t flags);
  int (*cancel)(void *ctx, uint8_t sim);
} bt_ussd;

typedef struct {
  int (*play_file)(void *ctx, const char *path, int loop, uint32_t token);
  int (*speak)(void *ctx, const char *lang, const char *text, uint32_t token); /* BT_CAP_TTS */
  int (*stop)(void *ctx);
  int (*volume)(void *ctx, uint8_t percent);
  int (*record_start)(void *ctx, const char *path);
  int (*record_stop)(void *ctx);
  int (*fm_tune)(void *ctx, uint32_t khz);             /* 0 switches FM off */
} bt_audio;

typedef struct {
  int (*torch)(void *ctx, int on);
  int (*vibrate)(void *ctx, uint32_t ms);
  int (*hotspot)(void *ctx, int on, const char *name, const char *password);
  int (*location_once)(void *ctx);                     /* answers with BT_EV_LOCATION */
} bt_misc;

typedef struct {
  /* TLS only. Certificates are checked by the port; pin may be NULL. */
  int (*open)(void *ctx, const char *host, uint16_t port, const char *sha256_pin, uint32_t *id);
  int (*write)(void *ctx, uint32_t id, const void *buf, size_t len);
  int (*close)(void *ctx, uint32_t id);
} bt_net;

typedef struct {
  const char *id;                 /* board, not shop name: "nokia-3210-4g-ta1618" */
  uint16_t width, height;         /* 128 to 320 wide, 128 to 400 high */
  uint16_t ppi;
  uint8_t sims;
  uint32_t caps;                  /* BT_CAP_ bits */
  uint32_t core_heap_bytes;       /* heap the core may use, framebuffer included */
} bt_device;

typedef struct {
  uint32_t abi;                   /* BT_PORT_ABI */
  uint32_t struct_size;           /* sizeof(bt_port) */
  void *ctx;                      /* passed back to every function */
  bt_device device;
  bt_sys sys; bt_display display; bt_store store;
  bt_tel tel; bt_sms sms; bt_ussd ussd; bt_audio audio; bt_misc misc;
  bt_net net;
} bt_port;

/* ---- the core ----------------------------------------------------------- */
typedef struct bt_core bt_core;

size_t   bt_core_size(void);
int      bt_core_init(bt_core *core, const bt_port *port, void *heap, size_t heap_len);
/* Call from one thread only. A port with several threads queues events first. */
void     bt_core_post(bt_core *core, const bt_event *ev);
/* Runs due work and draws what changed. Returns ms until it wants to run again,
 * or UINT32_MAX when only an event can wake it. */
uint32_t bt_core_step(bt_core *core);
void     bt_core_shutdown(bt_core *core);

#ifdef __cplusplus
}
#endif
#endif
