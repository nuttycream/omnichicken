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
    int direction;
    int motor_power[3];
} Shared;

int create_shared(Shared *shared);
int update_shared(int fd, Shared *shared);
int terminate_shared(int fd);
