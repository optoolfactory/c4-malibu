#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void pose_err_fun(double *nom_x, double *delta_x, double *out_5507604167430230215);
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_585279772538072850);
void pose_H_mod_fun(double *state, double *out_669132266250838920);
void pose_f_fun(double *state, double dt, double *out_2453325834672773498);
void pose_F_fun(double *state, double dt, double *out_4549377960337024196);
void pose_h_4(double *state, double *unused, double *out_8011155634050191369);
void pose_H_4(double *state, double *unused, double *out_6517214073002797641);
void pose_h_10(double *state, double *unused, double *out_4507811782309317926);
void pose_H_10(double *state, double *unused, double *out_1413779313229349907);
void pose_h_13(double *state, double *unused, double *out_231411476058046965);
void pose_H_13(double *state, double *unused, double *out_3304940247670464840);
void pose_h_14(double *state, double *unused, double *out_2922022349159013263);
void pose_H_14(double *state, double *unused, double *out_2553973216663313112);
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt);
}