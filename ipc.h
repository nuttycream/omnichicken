/* SUPER SPECIAL SECRET STUFF WE
 * GONNA USE TO COMMUNICATE
 * WITH RUST CODE SINCE
 * BEERMAN HATES RUST IN
 * THE PROJECT
 * */

#define MEM_NAME "omnigod"
#define MEM_SIZE sizeof(Shared)

// put the shit we want to
// send to the rust web server here
// observables like
// motor power
// direction
// rgb status
// etc
typedef struct {
    // we'll check for version
    // number per update
    // seems jank but the other option
    // is to check for modified 0/1
    // but the rust code needs W perms
    // which i dont want
    int ver;
    int direction;
    int motor_power[3];
    // bot can be either
    // line following: 0
    // obstacle tracking/avoidance: 1
    // man control: 2
    // wander mode: 3
    int bot_mode;

    // osbtacle stuff
    // whether or not it detects
    // an obstacle
    int obstacle;

    // mode to switch between
    // 0 - obstacle tracking
    // 1 - obstacle avoidance
    int obstacle_mode;

    // line following stuff
    int go_left;
    int go_right;
    // can be either
    // 0 -> four sensor mapped logic
    // 1 -> five sensor weighted average
    // 2 -> two sensor simple mode
    int sensor_mode;

    // 0 -> no
    // 1 -> yes
    int allow_rgb;

    int sensors[5];
} Shared;

int create_shared(Shared *shared);
int update_shared(int fd, Shared *shared);
int terminate_shared(int fd);
