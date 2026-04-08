#include "car.h"

namespace {
#define DIM 9
#define EDIM 9
#define MEDIM 9
typedef void (*Hfun)(double *, double *, double *);

double mass;

void set_mass(double x){ mass = x;}

double rotational_inertia;

void set_rotational_inertia(double x){ rotational_inertia = x;}

double center_to_front;

void set_center_to_front(double x){ center_to_front = x;}

double center_to_rear;

void set_center_to_rear(double x){ center_to_rear = x;}

double stiffness_front;

void set_stiffness_front(double x){ stiffness_front = x;}

double stiffness_rear;

void set_stiffness_rear(double x){ stiffness_rear = x;}
const static double MAHA_THRESH_25 = 3.8414588206941227;
const static double MAHA_THRESH_24 = 5.991464547107981;
const static double MAHA_THRESH_30 = 3.8414588206941227;
const static double MAHA_THRESH_26 = 3.8414588206941227;
const static double MAHA_THRESH_27 = 3.8414588206941227;
const static double MAHA_THRESH_29 = 3.8414588206941227;
const static double MAHA_THRESH_28 = 3.8414588206941227;
const static double MAHA_THRESH_31 = 3.8414588206941227;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_2563981641661437411) {
   out_2563981641661437411[0] = delta_x[0] + nom_x[0];
   out_2563981641661437411[1] = delta_x[1] + nom_x[1];
   out_2563981641661437411[2] = delta_x[2] + nom_x[2];
   out_2563981641661437411[3] = delta_x[3] + nom_x[3];
   out_2563981641661437411[4] = delta_x[4] + nom_x[4];
   out_2563981641661437411[5] = delta_x[5] + nom_x[5];
   out_2563981641661437411[6] = delta_x[6] + nom_x[6];
   out_2563981641661437411[7] = delta_x[7] + nom_x[7];
   out_2563981641661437411[8] = delta_x[8] + nom_x[8];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_1756350585921482825) {
   out_1756350585921482825[0] = -nom_x[0] + true_x[0];
   out_1756350585921482825[1] = -nom_x[1] + true_x[1];
   out_1756350585921482825[2] = -nom_x[2] + true_x[2];
   out_1756350585921482825[3] = -nom_x[3] + true_x[3];
   out_1756350585921482825[4] = -nom_x[4] + true_x[4];
   out_1756350585921482825[5] = -nom_x[5] + true_x[5];
   out_1756350585921482825[6] = -nom_x[6] + true_x[6];
   out_1756350585921482825[7] = -nom_x[7] + true_x[7];
   out_1756350585921482825[8] = -nom_x[8] + true_x[8];
}
void H_mod_fun(double *state, double *out_3063553486600896160) {
   out_3063553486600896160[0] = 1.0;
   out_3063553486600896160[1] = 0.0;
   out_3063553486600896160[2] = 0.0;
   out_3063553486600896160[3] = 0.0;
   out_3063553486600896160[4] = 0.0;
   out_3063553486600896160[5] = 0.0;
   out_3063553486600896160[6] = 0.0;
   out_3063553486600896160[7] = 0.0;
   out_3063553486600896160[8] = 0.0;
   out_3063553486600896160[9] = 0.0;
   out_3063553486600896160[10] = 1.0;
   out_3063553486600896160[11] = 0.0;
   out_3063553486600896160[12] = 0.0;
   out_3063553486600896160[13] = 0.0;
   out_3063553486600896160[14] = 0.0;
   out_3063553486600896160[15] = 0.0;
   out_3063553486600896160[16] = 0.0;
   out_3063553486600896160[17] = 0.0;
   out_3063553486600896160[18] = 0.0;
   out_3063553486600896160[19] = 0.0;
   out_3063553486600896160[20] = 1.0;
   out_3063553486600896160[21] = 0.0;
   out_3063553486600896160[22] = 0.0;
   out_3063553486600896160[23] = 0.0;
   out_3063553486600896160[24] = 0.0;
   out_3063553486600896160[25] = 0.0;
   out_3063553486600896160[26] = 0.0;
   out_3063553486600896160[27] = 0.0;
   out_3063553486600896160[28] = 0.0;
   out_3063553486600896160[29] = 0.0;
   out_3063553486600896160[30] = 1.0;
   out_3063553486600896160[31] = 0.0;
   out_3063553486600896160[32] = 0.0;
   out_3063553486600896160[33] = 0.0;
   out_3063553486600896160[34] = 0.0;
   out_3063553486600896160[35] = 0.0;
   out_3063553486600896160[36] = 0.0;
   out_3063553486600896160[37] = 0.0;
   out_3063553486600896160[38] = 0.0;
   out_3063553486600896160[39] = 0.0;
   out_3063553486600896160[40] = 1.0;
   out_3063553486600896160[41] = 0.0;
   out_3063553486600896160[42] = 0.0;
   out_3063553486600896160[43] = 0.0;
   out_3063553486600896160[44] = 0.0;
   out_3063553486600896160[45] = 0.0;
   out_3063553486600896160[46] = 0.0;
   out_3063553486600896160[47] = 0.0;
   out_3063553486600896160[48] = 0.0;
   out_3063553486600896160[49] = 0.0;
   out_3063553486600896160[50] = 1.0;
   out_3063553486600896160[51] = 0.0;
   out_3063553486600896160[52] = 0.0;
   out_3063553486600896160[53] = 0.0;
   out_3063553486600896160[54] = 0.0;
   out_3063553486600896160[55] = 0.0;
   out_3063553486600896160[56] = 0.0;
   out_3063553486600896160[57] = 0.0;
   out_3063553486600896160[58] = 0.0;
   out_3063553486600896160[59] = 0.0;
   out_3063553486600896160[60] = 1.0;
   out_3063553486600896160[61] = 0.0;
   out_3063553486600896160[62] = 0.0;
   out_3063553486600896160[63] = 0.0;
   out_3063553486600896160[64] = 0.0;
   out_3063553486600896160[65] = 0.0;
   out_3063553486600896160[66] = 0.0;
   out_3063553486600896160[67] = 0.0;
   out_3063553486600896160[68] = 0.0;
   out_3063553486600896160[69] = 0.0;
   out_3063553486600896160[70] = 1.0;
   out_3063553486600896160[71] = 0.0;
   out_3063553486600896160[72] = 0.0;
   out_3063553486600896160[73] = 0.0;
   out_3063553486600896160[74] = 0.0;
   out_3063553486600896160[75] = 0.0;
   out_3063553486600896160[76] = 0.0;
   out_3063553486600896160[77] = 0.0;
   out_3063553486600896160[78] = 0.0;
   out_3063553486600896160[79] = 0.0;
   out_3063553486600896160[80] = 1.0;
}
void f_fun(double *state, double dt, double *out_2972130432271852138) {
   out_2972130432271852138[0] = state[0];
   out_2972130432271852138[1] = state[1];
   out_2972130432271852138[2] = state[2];
   out_2972130432271852138[3] = state[3];
   out_2972130432271852138[4] = state[4];
   out_2972130432271852138[5] = dt*((-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]))*state[6] - 9.8100000000000005*state[8] + stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*state[1]) + (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*state[4])) + state[5];
   out_2972130432271852138[6] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*state[4])) + state[6];
   out_2972130432271852138[7] = state[7];
   out_2972130432271852138[8] = state[8];
}
void F_fun(double *state, double dt, double *out_1253511131448153906) {
   out_1253511131448153906[0] = 1;
   out_1253511131448153906[1] = 0;
   out_1253511131448153906[2] = 0;
   out_1253511131448153906[3] = 0;
   out_1253511131448153906[4] = 0;
   out_1253511131448153906[5] = 0;
   out_1253511131448153906[6] = 0;
   out_1253511131448153906[7] = 0;
   out_1253511131448153906[8] = 0;
   out_1253511131448153906[9] = 0;
   out_1253511131448153906[10] = 1;
   out_1253511131448153906[11] = 0;
   out_1253511131448153906[12] = 0;
   out_1253511131448153906[13] = 0;
   out_1253511131448153906[14] = 0;
   out_1253511131448153906[15] = 0;
   out_1253511131448153906[16] = 0;
   out_1253511131448153906[17] = 0;
   out_1253511131448153906[18] = 0;
   out_1253511131448153906[19] = 0;
   out_1253511131448153906[20] = 1;
   out_1253511131448153906[21] = 0;
   out_1253511131448153906[22] = 0;
   out_1253511131448153906[23] = 0;
   out_1253511131448153906[24] = 0;
   out_1253511131448153906[25] = 0;
   out_1253511131448153906[26] = 0;
   out_1253511131448153906[27] = 0;
   out_1253511131448153906[28] = 0;
   out_1253511131448153906[29] = 0;
   out_1253511131448153906[30] = 1;
   out_1253511131448153906[31] = 0;
   out_1253511131448153906[32] = 0;
   out_1253511131448153906[33] = 0;
   out_1253511131448153906[34] = 0;
   out_1253511131448153906[35] = 0;
   out_1253511131448153906[36] = 0;
   out_1253511131448153906[37] = 0;
   out_1253511131448153906[38] = 0;
   out_1253511131448153906[39] = 0;
   out_1253511131448153906[40] = 1;
   out_1253511131448153906[41] = 0;
   out_1253511131448153906[42] = 0;
   out_1253511131448153906[43] = 0;
   out_1253511131448153906[44] = 0;
   out_1253511131448153906[45] = dt*(stiffness_front*(-state[2] - state[3] + state[7])/(mass*state[1]) + (-stiffness_front - stiffness_rear)*state[5]/(mass*state[4]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[6]/(mass*state[4]));
   out_1253511131448153906[46] = -dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(mass*pow(state[1], 2));
   out_1253511131448153906[47] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1253511131448153906[48] = -dt*stiffness_front*state[0]/(mass*state[1]);
   out_1253511131448153906[49] = dt*((-1 - (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*pow(state[4], 2)))*state[6] - (-stiffness_front*state[0] - stiffness_rear*state[0])*state[5]/(mass*pow(state[4], 2)));
   out_1253511131448153906[50] = dt*(-stiffness_front*state[0] - stiffness_rear*state[0])/(mass*state[4]) + 1;
   out_1253511131448153906[51] = dt*(-state[4] + (-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(mass*state[4]));
   out_1253511131448153906[52] = dt*stiffness_front*state[0]/(mass*state[1]);
   out_1253511131448153906[53] = -9.8100000000000005*dt;
   out_1253511131448153906[54] = dt*(center_to_front*stiffness_front*(-state[2] - state[3] + state[7])/(rotational_inertia*state[1]) + (-center_to_front*stiffness_front + center_to_rear*stiffness_rear)*state[5]/(rotational_inertia*state[4]) + (-pow(center_to_front, 2)*stiffness_front - pow(center_to_rear, 2)*stiffness_rear)*state[6]/(rotational_inertia*state[4]));
   out_1253511131448153906[55] = -center_to_front*dt*stiffness_front*(-state[2] - state[3] + state[7])*state[0]/(rotational_inertia*pow(state[1], 2));
   out_1253511131448153906[56] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1253511131448153906[57] = -center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1253511131448153906[58] = dt*(-(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])*state[5]/(rotational_inertia*pow(state[4], 2)) - (-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])*state[6]/(rotational_inertia*pow(state[4], 2)));
   out_1253511131448153906[59] = dt*(-center_to_front*stiffness_front*state[0] + center_to_rear*stiffness_rear*state[0])/(rotational_inertia*state[4]);
   out_1253511131448153906[60] = dt*(-pow(center_to_front, 2)*stiffness_front*state[0] - pow(center_to_rear, 2)*stiffness_rear*state[0])/(rotational_inertia*state[4]) + 1;
   out_1253511131448153906[61] = center_to_front*dt*stiffness_front*state[0]/(rotational_inertia*state[1]);
   out_1253511131448153906[62] = 0;
   out_1253511131448153906[63] = 0;
   out_1253511131448153906[64] = 0;
   out_1253511131448153906[65] = 0;
   out_1253511131448153906[66] = 0;
   out_1253511131448153906[67] = 0;
   out_1253511131448153906[68] = 0;
   out_1253511131448153906[69] = 0;
   out_1253511131448153906[70] = 1;
   out_1253511131448153906[71] = 0;
   out_1253511131448153906[72] = 0;
   out_1253511131448153906[73] = 0;
   out_1253511131448153906[74] = 0;
   out_1253511131448153906[75] = 0;
   out_1253511131448153906[76] = 0;
   out_1253511131448153906[77] = 0;
   out_1253511131448153906[78] = 0;
   out_1253511131448153906[79] = 0;
   out_1253511131448153906[80] = 1;
}
void h_25(double *state, double *unused, double *out_1579253975672997221) {
   out_1579253975672997221[0] = state[6];
}
void H_25(double *state, double *unused, double *out_3938862230939899140) {
   out_3938862230939899140[0] = 0;
   out_3938862230939899140[1] = 0;
   out_3938862230939899140[2] = 0;
   out_3938862230939899140[3] = 0;
   out_3938862230939899140[4] = 0;
   out_3938862230939899140[5] = 0;
   out_3938862230939899140[6] = 1;
   out_3938862230939899140[7] = 0;
   out_3938862230939899140[8] = 0;
}
void h_24(double *state, double *unused, double *out_5873775785391645561) {
   out_5873775785391645561[0] = state[4];
   out_5873775785391645561[1] = state[5];
}
void H_24(double *state, double *unused, double *out_7496787829742222276) {
   out_7496787829742222276[0] = 0;
   out_7496787829742222276[1] = 0;
   out_7496787829742222276[2] = 0;
   out_7496787829742222276[3] = 0;
   out_7496787829742222276[4] = 1;
   out_7496787829742222276[5] = 0;
   out_7496787829742222276[6] = 0;
   out_7496787829742222276[7] = 0;
   out_7496787829742222276[8] = 0;
   out_7496787829742222276[9] = 0;
   out_7496787829742222276[10] = 0;
   out_7496787829742222276[11] = 0;
   out_7496787829742222276[12] = 0;
   out_7496787829742222276[13] = 0;
   out_7496787829742222276[14] = 1;
   out_7496787829742222276[15] = 0;
   out_7496787829742222276[16] = 0;
   out_7496787829742222276[17] = 0;
}
void h_30(double *state, double *unused, double *out_1500539851719172890) {
   out_1500539851719172890[0] = state[4];
}
void H_30(double *state, double *unused, double *out_6457195189447147767) {
   out_6457195189447147767[0] = 0;
   out_6457195189447147767[1] = 0;
   out_6457195189447147767[2] = 0;
   out_6457195189447147767[3] = 0;
   out_6457195189447147767[4] = 1;
   out_6457195189447147767[5] = 0;
   out_6457195189447147767[6] = 0;
   out_6457195189447147767[7] = 0;
   out_6457195189447147767[8] = 0;
}
void h_26(double *state, double *unused, double *out_3501133415941672755) {
   out_3501133415941672755[0] = state[7];
}
void H_26(double *state, double *unused, double *out_197358912065842916) {
   out_197358912065842916[0] = 0;
   out_197358912065842916[1] = 0;
   out_197358912065842916[2] = 0;
   out_197358912065842916[3] = 0;
   out_197358912065842916[4] = 0;
   out_197358912065842916[5] = 0;
   out_197358912065842916[6] = 0;
   out_197358912065842916[7] = 1;
   out_197358912065842916[8] = 0;
}
void h_27(double *state, double *unused, double *out_6580927243333842866) {
   out_6580927243333842866[0] = state[3];
}
void H_27(double *state, double *unused, double *out_4282431877646722856) {
   out_4282431877646722856[0] = 0;
   out_4282431877646722856[1] = 0;
   out_4282431877646722856[2] = 0;
   out_4282431877646722856[3] = 1;
   out_4282431877646722856[4] = 0;
   out_4282431877646722856[5] = 0;
   out_4282431877646722856[6] = 0;
   out_4282431877646722856[7] = 0;
   out_4282431877646722856[8] = 0;
}
void h_29(double *state, double *unused, double *out_189907983016508070) {
   out_189907983016508070[0] = state[1];
}
void H_29(double *state, double *unused, double *out_6967426533761539951) {
   out_6967426533761539951[0] = 0;
   out_6967426533761539951[1] = 1;
   out_6967426533761539951[2] = 0;
   out_6967426533761539951[3] = 0;
   out_6967426533761539951[4] = 0;
   out_6967426533761539951[5] = 0;
   out_6967426533761539951[6] = 0;
   out_6967426533761539951[7] = 0;
   out_6967426533761539951[8] = 0;
}
void h_28(double *state, double *unused, double *out_5413183442257701129) {
   out_5413183442257701129[0] = state[0];
}
void H_28(double *state, double *unused, double *out_1885027516692009377) {
   out_1885027516692009377[0] = 1;
   out_1885027516692009377[1] = 0;
   out_1885027516692009377[2] = 0;
   out_1885027516692009377[3] = 0;
   out_1885027516692009377[4] = 0;
   out_1885027516692009377[5] = 0;
   out_1885027516692009377[6] = 0;
   out_1885027516692009377[7] = 0;
   out_1885027516692009377[8] = 0;
}
void h_31(double *state, double *unused, double *out_2282429500755504431) {
   out_2282429500755504431[0] = state[8];
}
void H_31(double *state, double *unused, double *out_428849190167508560) {
   out_428849190167508560[0] = 0;
   out_428849190167508560[1] = 0;
   out_428849190167508560[2] = 0;
   out_428849190167508560[3] = 0;
   out_428849190167508560[4] = 0;
   out_428849190167508560[5] = 0;
   out_428849190167508560[6] = 0;
   out_428849190167508560[7] = 0;
   out_428849190167508560[8] = 1;
}
#include <eigen3/Eigen/Dense>
#include <iostream>

typedef Eigen::Matrix<double, DIM, DIM, Eigen::RowMajor> DDM;
typedef Eigen::Matrix<double, EDIM, EDIM, Eigen::RowMajor> EEM;
typedef Eigen::Matrix<double, DIM, EDIM, Eigen::RowMajor> DEM;

void predict(double *in_x, double *in_P, double *in_Q, double dt) {
  typedef Eigen::Matrix<double, MEDIM, MEDIM, Eigen::RowMajor> RRM;

  double nx[DIM] = {0};
  double in_F[EDIM*EDIM] = {0};

  // functions from sympy
  f_fun(in_x, dt, nx);
  F_fun(in_x, dt, in_F);


  EEM F(in_F);
  EEM P(in_P);
  EEM Q(in_Q);

  RRM F_main = F.topLeftCorner(MEDIM, MEDIM);
  P.topLeftCorner(MEDIM, MEDIM) = (F_main * P.topLeftCorner(MEDIM, MEDIM)) * F_main.transpose();
  P.topRightCorner(MEDIM, EDIM - MEDIM) = F_main * P.topRightCorner(MEDIM, EDIM - MEDIM);
  P.bottomLeftCorner(EDIM - MEDIM, MEDIM) = P.bottomLeftCorner(EDIM - MEDIM, MEDIM) * F_main.transpose();

  P = P + dt*Q;

  // copy out state
  memcpy(in_x, nx, DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
}

// note: extra_args dim only correct when null space projecting
// otherwise 1
template <int ZDIM, int EADIM, bool MAHA_TEST>
void update(double *in_x, double *in_P, Hfun h_fun, Hfun H_fun, Hfun Hea_fun, double *in_z, double *in_R, double *in_ea, double MAHA_THRESHOLD) {
  typedef Eigen::Matrix<double, ZDIM, ZDIM, Eigen::RowMajor> ZZM;
  typedef Eigen::Matrix<double, ZDIM, DIM, Eigen::RowMajor> ZDM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, EDIM, Eigen::RowMajor> XEM;
  //typedef Eigen::Matrix<double, EDIM, ZDIM, Eigen::RowMajor> EZM;
  typedef Eigen::Matrix<double, Eigen::Dynamic, 1> X1M;
  typedef Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor> XXM;

  double in_hx[ZDIM] = {0};
  double in_H[ZDIM * DIM] = {0};
  double in_H_mod[EDIM * DIM] = {0};
  double delta_x[EDIM] = {0};
  double x_new[DIM] = {0};


  // state x, P
  Eigen::Matrix<double, ZDIM, 1> z(in_z);
  EEM P(in_P);
  ZZM pre_R(in_R);

  // functions from sympy
  h_fun(in_x, in_ea, in_hx);
  H_fun(in_x, in_ea, in_H);
  ZDM pre_H(in_H);

  // get y (y = z - hx)
  Eigen::Matrix<double, ZDIM, 1> pre_y(in_hx); pre_y = z - pre_y;
  X1M y; XXM H; XXM R;
  if (Hea_fun){
    typedef Eigen::Matrix<double, ZDIM, EADIM, Eigen::RowMajor> ZAM;
    double in_Hea[ZDIM * EADIM] = {0};
    Hea_fun(in_x, in_ea, in_Hea);
    ZAM Hea(in_Hea);
    XXM A = Hea.transpose().fullPivLu().kernel();


    y = A.transpose() * pre_y;
    H = A.transpose() * pre_H;
    R = A.transpose() * pre_R * A;
  } else {
    y = pre_y;
    H = pre_H;
    R = pre_R;
  }
  // get modified H
  H_mod_fun(in_x, in_H_mod);
  DEM H_mod(in_H_mod);
  XEM H_err = H * H_mod;

  // Do mahalobis distance test
  if (MAHA_TEST){
    XXM a = (H_err * P * H_err.transpose() + R).inverse();
    double maha_dist = y.transpose() * a * y;
    if (maha_dist > MAHA_THRESHOLD){
      R = 1.0e16 * R;
    }
  }

  // Outlier resilient weighting
  double weight = 1;//(1.5)/(1 + y.squaredNorm()/R.sum());

  // kalman gains and I_KH
  XXM S = ((H_err * P) * H_err.transpose()) + R/weight;
  XEM KT = S.fullPivLu().solve(H_err * P.transpose());
  //EZM K = KT.transpose(); TODO: WHY DOES THIS NOT COMPILE?
  //EZM K = S.fullPivLu().solve(H_err * P.transpose()).transpose();
  //std::cout << "Here is the matrix rot:\n" << K << std::endl;
  EEM I_KH = Eigen::Matrix<double, EDIM, EDIM>::Identity() - (KT.transpose() * H_err);

  // update state by injecting dx
  Eigen::Matrix<double, EDIM, 1> dx(delta_x);
  dx  = (KT.transpose() * y);
  memcpy(delta_x, dx.data(), EDIM * sizeof(double));
  err_fun(in_x, delta_x, x_new);
  Eigen::Matrix<double, DIM, 1> x(x_new);

  // update cov
  P = ((I_KH * P) * I_KH.transpose()) + ((KT.transpose() * R) * KT);

  // copy out state
  memcpy(in_x, x.data(), DIM * sizeof(double));
  memcpy(in_P, P.data(), EDIM * EDIM * sizeof(double));
  memcpy(in_z, y.data(), y.rows() * sizeof(double));
}




}
extern "C" {

void car_update_25(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_25, H_25, NULL, in_z, in_R, in_ea, MAHA_THRESH_25);
}
void car_update_24(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<2, 3, 0>(in_x, in_P, h_24, H_24, NULL, in_z, in_R, in_ea, MAHA_THRESH_24);
}
void car_update_30(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_30, H_30, NULL, in_z, in_R, in_ea, MAHA_THRESH_30);
}
void car_update_26(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_26, H_26, NULL, in_z, in_R, in_ea, MAHA_THRESH_26);
}
void car_update_27(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_27, H_27, NULL, in_z, in_R, in_ea, MAHA_THRESH_27);
}
void car_update_29(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_29, H_29, NULL, in_z, in_R, in_ea, MAHA_THRESH_29);
}
void car_update_28(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_28, H_28, NULL, in_z, in_R, in_ea, MAHA_THRESH_28);
}
void car_update_31(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<1, 3, 0>(in_x, in_P, h_31, H_31, NULL, in_z, in_R, in_ea, MAHA_THRESH_31);
}
void car_err_fun(double *nom_x, double *delta_x, double *out_2563981641661437411) {
  err_fun(nom_x, delta_x, out_2563981641661437411);
}
void car_inv_err_fun(double *nom_x, double *true_x, double *out_1756350585921482825) {
  inv_err_fun(nom_x, true_x, out_1756350585921482825);
}
void car_H_mod_fun(double *state, double *out_3063553486600896160) {
  H_mod_fun(state, out_3063553486600896160);
}
void car_f_fun(double *state, double dt, double *out_2972130432271852138) {
  f_fun(state,  dt, out_2972130432271852138);
}
void car_F_fun(double *state, double dt, double *out_1253511131448153906) {
  F_fun(state,  dt, out_1253511131448153906);
}
void car_h_25(double *state, double *unused, double *out_1579253975672997221) {
  h_25(state, unused, out_1579253975672997221);
}
void car_H_25(double *state, double *unused, double *out_3938862230939899140) {
  H_25(state, unused, out_3938862230939899140);
}
void car_h_24(double *state, double *unused, double *out_5873775785391645561) {
  h_24(state, unused, out_5873775785391645561);
}
void car_H_24(double *state, double *unused, double *out_7496787829742222276) {
  H_24(state, unused, out_7496787829742222276);
}
void car_h_30(double *state, double *unused, double *out_1500539851719172890) {
  h_30(state, unused, out_1500539851719172890);
}
void car_H_30(double *state, double *unused, double *out_6457195189447147767) {
  H_30(state, unused, out_6457195189447147767);
}
void car_h_26(double *state, double *unused, double *out_3501133415941672755) {
  h_26(state, unused, out_3501133415941672755);
}
void car_H_26(double *state, double *unused, double *out_197358912065842916) {
  H_26(state, unused, out_197358912065842916);
}
void car_h_27(double *state, double *unused, double *out_6580927243333842866) {
  h_27(state, unused, out_6580927243333842866);
}
void car_H_27(double *state, double *unused, double *out_4282431877646722856) {
  H_27(state, unused, out_4282431877646722856);
}
void car_h_29(double *state, double *unused, double *out_189907983016508070) {
  h_29(state, unused, out_189907983016508070);
}
void car_H_29(double *state, double *unused, double *out_6967426533761539951) {
  H_29(state, unused, out_6967426533761539951);
}
void car_h_28(double *state, double *unused, double *out_5413183442257701129) {
  h_28(state, unused, out_5413183442257701129);
}
void car_H_28(double *state, double *unused, double *out_1885027516692009377) {
  H_28(state, unused, out_1885027516692009377);
}
void car_h_31(double *state, double *unused, double *out_2282429500755504431) {
  h_31(state, unused, out_2282429500755504431);
}
void car_H_31(double *state, double *unused, double *out_428849190167508560) {
  H_31(state, unused, out_428849190167508560);
}
void car_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
void car_set_mass(double x) {
  set_mass(x);
}
void car_set_rotational_inertia(double x) {
  set_rotational_inertia(x);
}
void car_set_center_to_front(double x) {
  set_center_to_front(x);
}
void car_set_center_to_rear(double x) {
  set_center_to_rear(x);
}
void car_set_stiffness_front(double x) {
  set_stiffness_front(x);
}
void car_set_stiffness_rear(double x) {
  set_stiffness_rear(x);
}
}

const EKF car = {
  .name = "car",
  .kinds = { 25, 24, 30, 26, 27, 29, 28, 31 },
  .feature_kinds = {  },
  .f_fun = car_f_fun,
  .F_fun = car_F_fun,
  .err_fun = car_err_fun,
  .inv_err_fun = car_inv_err_fun,
  .H_mod_fun = car_H_mod_fun,
  .predict = car_predict,
  .hs = {
    { 25, car_h_25 },
    { 24, car_h_24 },
    { 30, car_h_30 },
    { 26, car_h_26 },
    { 27, car_h_27 },
    { 29, car_h_29 },
    { 28, car_h_28 },
    { 31, car_h_31 },
  },
  .Hs = {
    { 25, car_H_25 },
    { 24, car_H_24 },
    { 30, car_H_30 },
    { 26, car_H_26 },
    { 27, car_H_27 },
    { 29, car_H_29 },
    { 28, car_H_28 },
    { 31, car_H_31 },
  },
  .updates = {
    { 25, car_update_25 },
    { 24, car_update_24 },
    { 30, car_update_30 },
    { 26, car_update_26 },
    { 27, car_update_27 },
    { 29, car_update_29 },
    { 28, car_update_28 },
    { 31, car_update_31 },
  },
  .Hes = {
  },
  .sets = {
    { "mass", car_set_mass },
    { "rotational_inertia", car_set_rotational_inertia },
    { "center_to_front", car_set_center_to_front },
    { "center_to_rear", car_set_center_to_rear },
    { "stiffness_front", car_set_stiffness_front },
    { "stiffness_rear", car_set_stiffness_rear },
  },
  .extra_routines = {
  },
};

ekf_lib_init(car)
