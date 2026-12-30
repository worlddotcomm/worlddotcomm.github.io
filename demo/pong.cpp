const int COURT_W = 640;
const int COURT_H = 360;
const int PADDLE_W = 10;
const int PADDLE_H = 70;
const int BALL = 10;

double player_y;
double cpu_y;
double ball_x;
double ball_y;
double ball_vx;
double ball_vy;
int player_score;
int cpu_score;
int player_dir;
int game_over;

/* Keeps a paddle inside the court */
double clamp_paddle(double y) {
    if (y < 0) {
        return 0;
    }
    if (y > COURT_H - PADDLE_H) {
        return COURT_H - PADDLE_H;
    }
    return y;
}

/* Puts the ball in the middle */
void serve_ball(int direction) {
    ball_x = (COURT_W - BALL) / 2.0;
    ball_y = (COURT_H - BALL) / 2.0;
    ball_vx = 4.33 * direction;
    ball_vy = 2.0 * direction;
}

void pong_reset(void) {
    player_y = (COURT_H - PADDLE_H) / 2.0;
    cpu_y = player_y;
    player_score = 0;
    cpu_score = 0;
    player_dir = 0;
    game_over = 0;
    serve_ball(1);
}

/* Returns 1 if the ball overlaps the paddle */
int hits_paddle(double paddle_x, double paddle_y) {
    if (ball_x + BALL < paddle_x) {
        return 0;
    }
    if (ball_x > paddle_x + PADDLE_W) {
        return 0;
    }
    if (ball_y + BALL < paddle_y) {
        return 0;
    }
    if (ball_y > paddle_y + PADDLE_H) {
        return 0;
    }
    return 1;
}

/* Moves the computer paddle toward the ball */
void move_cpu(void) {
    double target = ball_y + BALL / 2.0 - PADDLE_H / 2.0;
    double speed = 3.33;

    if (cpu_y < target - speed) {
        cpu_y = cpu_y + speed;
    }
    else if (cpu_y > target + speed) {
        cpu_y = cpu_y - speed;
    }
    else {
        cpu_y = target;
    }
    cpu_y = clamp_paddle(cpu_y);
}

void check_paddles(void) {
    double offset;
    int cpu_x = COURT_W - 16 - PADDLE_W;

    if (ball_vx < 0 && hits_paddle(16, player_y)) {
        ball_x = 16 + PADDLE_W;
        ball_vx = -ball_vx * 1.05;
        offset = (ball_y + BALL / 2.0)
               - (player_y + PADDLE_H / 2.0);
        ball_vy = ball_vy + offset * 4.0 / 60;
    }
    if (ball_vx > 0 && hits_paddle(cpu_x, cpu_y)) {
        ball_x = cpu_x - BALL;
        ball_vx = -ball_vx * 1.05;
        offset = (ball_y + BALL / 2.0)
               - (cpu_y + PADDLE_H / 2.0);
        ball_vy = ball_vy + offset * 4.0 / 60;
    }
}

void check_score(void) {
    if (ball_x + BALL < 0) {
        cpu_score = cpu_score + 1;
        serve_ball(1);
    }
    else if (ball_x > COURT_W) {
        player_score = player_score + 1;
        serve_ball(-1);
    }

    if (player_score >= 5 || cpu_score >= 5) {
        game_over = 1;
    }
}

/* Runs once every frame */
void pong_update(void) {
    if (game_over == 1) {
        return;
    }

    player_y = player_y + player_dir * 5.33;
    player_y = clamp_paddle(player_y);
    move_cpu();

    ball_x = ball_x + ball_vx;
    ball_y = ball_y + ball_vy;

    if (ball_y < 0) {
        ball_y = 0;
        ball_vy = -ball_vy;
    }
    if (ball_y + BALL > COURT_H) {
        ball_y = COURT_H - BALL;
        ball_vy = -ball_vy;
    }

    check_paddles();
    check_score();
}
