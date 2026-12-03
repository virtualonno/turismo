/* Clears the movie's play flag and asks the MDEC and CD to stop. */
extern signed char g_gtend_movie_play[];
void movie_stop(void);

void movie_request_stop(void)
{
    g_gtend_movie_play[0] = 0;
    movie_stop();
}
