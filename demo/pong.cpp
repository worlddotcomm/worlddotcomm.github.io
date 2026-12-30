/* Pong in C++. Player vs computer, first to 5. */

const int COURT_W = 640;
const int COURT_H = 360;
const int PADDLE_W = 10;
const int PADDLE_H = 70;
const int BALL = 10;
const int WIN_SCORE = 5;

double player_y, cpu_y, ball_x, ball_y, ball_vx, ball_vy;
int player_score, cpu_score, player_dir, game_over;

/* Keeps a paddle inside the court */
double clamp_paddle(double y) {
    if (y < 0) return 0;
    if (y > COURT_H - PADDLE_H) return COURT_H - PADDLE_H;
    return y;
}

/* Puts the ball in the middle and sends it left or right */
void serve_ball(int direction) {
    ball_x = COURT_W / 2.0 - BALL / 2.0;
    ball_y = COURT_H / 2.0 - BALL / 2.0;
    ball_vx = 260.0 * direction;
    ball_vy = 120.0 * direction;
}

extern "C" void pong_reset(void) {
    player_y = COURT_H / 2.0 - PADDLE_H / 2.0;
    cpu_y = player_y;
    player_score = 0;
    cpu_score = 0;
    player_dir = 0;
    game_over = 0;
    serve_ball(1);
}

/* Returns 1 if the ball overlaps the paddle */
int hits_paddle(double paddle_x, double paddle_y) {
    if (ball_x + BALL < paddle_x || ball_x > paddle_x + PADDLE_W) return 0;
    if (ball_y + BALL < paddle_y || ball_y > paddle_y + PADDLE_H) return 0;
    return 1;
}

extern "C" void pong_update(double dt) {
    if (game_over) return;
    if (dt > 0.05) dt = 0.05;

    player_y = clamp_paddle(player_y + player_dir * 320.0 * dt);

    /* Computer paddle follows the ball, but not too fast */
    double target = ball_y + BALL / 2.0 - PADDLE_H / 2.0;
    double step = 200.0 * dt;
    if (target > cpu_y + step) cpu_y += step;
    else if (target < cpu_y - step) cpu_y -= step;
    else cpu_y = target;
    cpu_y = clamp_paddle(cpu_y);

    ball_x += ball_vx * dt;
    ball_y += ball_vy * dt;

    if (ball_y < 0) { ball_y = 0; ball_vy = -ball_vy; }
    if (ball_y + BALL > COURT_H) { ball_y = COURT_H - BALL; ball_vy = -ball_vy; }

    if (ball_vx < 0 && hits_paddle(16, player_y)) {
        ball_x = 16 + PADDLE_W;
        ball_vx = -ball_vx * 1.05;
        ball_vy += ((ball_y + BALL / 2.0) - (player_y + PADDLE_H / 2.0)) * 4.0;
    }
    if (ball_vx > 0 && hits_paddle(COURT_W - 16 - PADDLE_W, cpu_y)) {
        ball_x = COURT_W - 16 - PADDLE_W - BALL;
        ball_vx = -ball_vx * 1.05;
        ball_vy += ((ball_y + BALL / 2.0) - (cpu_y + PADDLE_H / 2.0)) * 4.0;
    }

    if (ball_x + BALL < 0) { cpu_score++; serve_ball(1); }
    else if (ball_x > COURT_W) { player_score++; serve_ball(-1); }

    if (player_score >= WIN_SCORE || cpu_score >= WIN_SCORE) game_over = 1;
}

/* dir is -1 for up, 1 for down, 0 to stop */
extern "C" void pong_set_dir(int dir) { player_dir = dir; }

extern "C" void pong_set_player_center(double y) {
    player_y = clamp_paddle(y - PADDLE_H / 2.0);
    player_dir = 0;
}

extern "C" double pong_player_y(void) { return player_y; }
extern "C" double pong_cpu_y(void) { return cpu_y; }
extern "C" double pong_ball_x(void) { return ball_x; }
extern "C" double pong_ball_y(void) { return ball_y; }
extern "C" int pong_player_score(void) { return player_score; }
extern "C" int pong_cpu_score(void) { return cpu_score; }
extern "C" int pong_game_over(void) { return game_over; }
