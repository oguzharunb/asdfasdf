#include "camera.h"
#include <math.h>
#include <stdlib.h>

#ifndef M_PI
# define M_PI 3.14159265358979323846
#endif

t_camera *init_camera(void)
{
    t_camera *cam = malloc(sizeof(t_camera));
    t_vec3 look_at = vec(0,0,0);
    t_vec3 world_up = vec(0,1,0);

    cam->origin = vec(CAMERA_POS_X, CAMERA_POS_Y, CAMERA_POS_Z);

    cam->forward = vec_normalize(vec_sub(look_at, cam->origin));
    cam->right   = vec_normalize(vec_cross(cam->forward, world_up));
    cam->up      = vec_cross(cam->right, cam->forward);

    double theta = FOV * M_PI / 180.0;
    double h = tan(theta / 2.0);

    cam->viewport_h = 2.0 * h;
    cam->viewport_w = cam->viewport_h * ASPECT_RATIO;

    cam->horizontal = vec_mul(cam->right, cam->viewport_w);
    cam->vertical   = vec_mul(cam->up, cam->viewport_h);

    cam->focus_dist = vec_length(vec_sub(look_at, cam->origin));

    cam->lower_left = vec_sub(
                         vec_sub(
                             vec_add(cam->origin,
                                 vec_mul(cam->forward, cam->focus_dist)),
                             vec_mul(cam->horizontal, 0.5)),
                         vec_mul(cam->vertical, 0.5)
                      );

    return cam;
}
