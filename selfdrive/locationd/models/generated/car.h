#pragma once
#include "rednose/helpers/ekf.h"
extern "C" {
void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea);
void car_err_fun(double *nom_x, double *delta_x, double *out_2563981641661437411);
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1756350585921482825);
void car_H_mod_fun(double *state, double *out_3063553486600896160);
void car_f_fun(double *state, double dt, double *out_2972130432271852138);
void car_F_fun(double *state, double dt, double *out_1253511131448153906);
void car_h_25(double *state, double *unused, double *out_1579253975672997221);
void car_H_25(double *state, double *unused, double *out_3938862230939899140);
void car_h_24(double *state, double *unused, double *out_5873775785391645561);
void car_H_24(double *state, double *unused, double *out_7496787829742222276);
void car_h_30(double *state, double *unused, double *out_1500539851719172890);
void car_H_30(double *state, double *unused, double *out_6457195189447147767);
void car_h_26(double *state, double *unused, double *out_3501133415941672755);
void car_H_26(double *state, double *unused, double *out_197358912065842916);
void car_h_27(double *state, double *unused, double *out_6580927243333842866);
void car_H_27(double *state, double *unused, double *out_4282431877646722856);
void car_h_29(double *state, double *unused, double *out_189907983016508070);
void car_H_29(double *state, double *unused, double *out_6967426533761539951);
void car_h_28(double *state, double *unused, double *out_5413183442257701129);
void car_H_28(double *state, double *unused, double *out_1885027516692009377);
void car_h_31(double *state, double *unused, double *out_2282429500755504431);
void car_H_31(double *state, double *unused, double *out_428849190167508560);
void car_predict(double *in_x, double *in_P, double *in_Q, double dt);
void car_set_mass(double x);
void car_set_rotational_inertia(double x);
void car_set_center_to_front(double x);
void car_set_center_to_rear(double x);
void car_set_stiffness_front(double x);
void car_set_stiffness_rear(double x);
}