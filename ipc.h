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
    int obstacle;

    int go_left;
    int go_right;

    int sensors[4];
} Shared;

int create_shared(Shared *shared);
int update_shared(int fd, Shared *shared);
int terminate_shared(int fd);
