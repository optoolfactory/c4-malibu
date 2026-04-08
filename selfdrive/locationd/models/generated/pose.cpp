#include "pose.h"

namespace {
#define DIM 18
#define EDIM 18
#define MEDIM 18
typedef void (*Hfun)(double *, double *, double *);
const static double MAHA_THRESH_4 = 7.814727903251177;
const static double MAHA_THRESH_10 = 7.814727903251177;
const static double MAHA_THRESH_13 = 7.814727903251177;
const static double MAHA_THRESH_14 = 7.814727903251177;

/******************************************************************************
 *                      Code generated with SymPy 1.14.0                      *
 *                                                                            *
 *              See http://www.sympy.org/ for more information.               *
 *                                                                            *
 *                         This file is part of 'ekf'                         *
 ******************************************************************************/
void err_fun(double *nom_x, double *delta_x, double *out_5507604167430230215) {
   out_5507604167430230215[0] = delta_x[0] + nom_x[0];
   out_5507604167430230215[1] = delta_x[1] + nom_x[1];
   out_5507604167430230215[2] = delta_x[2] + nom_x[2];
   out_5507604167430230215[3] = delta_x[3] + nom_x[3];
   out_5507604167430230215[4] = delta_x[4] + nom_x[4];
   out_5507604167430230215[5] = delta_x[5] + nom_x[5];
   out_5507604167430230215[6] = delta_x[6] + nom_x[6];
   out_5507604167430230215[7] = delta_x[7] + nom_x[7];
   out_5507604167430230215[8] = delta_x[8] + nom_x[8];
   out_5507604167430230215[9] = delta_x[9] + nom_x[9];
   out_5507604167430230215[10] = delta_x[10] + nom_x[10];
   out_5507604167430230215[11] = delta_x[11] + nom_x[11];
   out_5507604167430230215[12] = delta_x[12] + nom_x[12];
   out_5507604167430230215[13] = delta_x[13] + nom_x[13];
   out_5507604167430230215[14] = delta_x[14] + nom_x[14];
   out_5507604167430230215[15] = delta_x[15] + nom_x[15];
   out_5507604167430230215[16] = delta_x[16] + nom_x[16];
   out_5507604167430230215[17] = delta_x[17] + nom_x[17];
}
void inv_err_fun(double *nom_x, double *true_x, double *out_585279772538072850) {
   out_585279772538072850[0] = -nom_x[0] + true_x[0];
   out_585279772538072850[1] = -nom_x[1] + true_x[1];
   out_585279772538072850[2] = -nom_x[2] + true_x[2];
   out_585279772538072850[3] = -nom_x[3] + true_x[3];
   out_585279772538072850[4] = -nom_x[4] + true_x[4];
   out_585279772538072850[5] = -nom_x[5] + true_x[5];
   out_585279772538072850[6] = -nom_x[6] + true_x[6];
   out_585279772538072850[7] = -nom_x[7] + true_x[7];
   out_585279772538072850[8] = -nom_x[8] + true_x[8];
   out_585279772538072850[9] = -nom_x[9] + true_x[9];
   out_585279772538072850[10] = -nom_x[10] + true_x[10];
   out_585279772538072850[11] = -nom_x[11] + true_x[11];
   out_585279772538072850[12] = -nom_x[12] + true_x[12];
   out_585279772538072850[13] = -nom_x[13] + true_x[13];
   out_585279772538072850[14] = -nom_x[14] + true_x[14];
   out_585279772538072850[15] = -nom_x[15] + true_x[15];
   out_585279772538072850[16] = -nom_x[16] + true_x[16];
   out_585279772538072850[17] = -nom_x[17] + true_x[17];
}
void H_mod_fun(double *state, double *out_669132266250838920) {
   out_669132266250838920[0] = 1.0;
   out_669132266250838920[1] = 0.0;
   out_669132266250838920[2] = 0.0;
   out_669132266250838920[3] = 0.0;
   out_669132266250838920[4] = 0.0;
   out_669132266250838920[5] = 0.0;
   out_669132266250838920[6] = 0.0;
   out_669132266250838920[7] = 0.0;
   out_669132266250838920[8] = 0.0;
   out_669132266250838920[9] = 0.0;
   out_669132266250838920[10] = 0.0;
   out_669132266250838920[11] = 0.0;
   out_669132266250838920[12] = 0.0;
   out_669132266250838920[13] = 0.0;
   out_669132266250838920[14] = 0.0;
   out_669132266250838920[15] = 0.0;
   out_669132266250838920[16] = 0.0;
   out_669132266250838920[17] = 0.0;
   out_669132266250838920[18] = 0.0;
   out_669132266250838920[19] = 1.0;
   out_669132266250838920[20] = 0.0;
   out_669132266250838920[21] = 0.0;
   out_669132266250838920[22] = 0.0;
   out_669132266250838920[23] = 0.0;
   out_669132266250838920[24] = 0.0;
   out_669132266250838920[25] = 0.0;
   out_669132266250838920[26] = 0.0;
   out_669132266250838920[27] = 0.0;
   out_669132266250838920[28] = 0.0;
   out_669132266250838920[29] = 0.0;
   out_669132266250838920[30] = 0.0;
   out_669132266250838920[31] = 0.0;
   out_669132266250838920[32] = 0.0;
   out_669132266250838920[33] = 0.0;
   out_669132266250838920[34] = 0.0;
   out_669132266250838920[35] = 0.0;
   out_669132266250838920[36] = 0.0;
   out_669132266250838920[37] = 0.0;
   out_669132266250838920[38] = 1.0;
   out_669132266250838920[39] = 0.0;
   out_669132266250838920[40] = 0.0;
   out_669132266250838920[41] = 0.0;
   out_669132266250838920[42] = 0.0;
   out_669132266250838920[43] = 0.0;
   out_669132266250838920[44] = 0.0;
   out_669132266250838920[45] = 0.0;
   out_669132266250838920[46] = 0.0;
   out_669132266250838920[47] = 0.0;
   out_669132266250838920[48] = 0.0;
   out_669132266250838920[49] = 0.0;
   out_669132266250838920[50] = 0.0;
   out_669132266250838920[51] = 0.0;
   out_669132266250838920[52] = 0.0;
   out_669132266250838920[53] = 0.0;
   out_669132266250838920[54] = 0.0;
   out_669132266250838920[55] = 0.0;
   out_669132266250838920[56] = 0.0;
   out_669132266250838920[57] = 1.0;
   out_669132266250838920[58] = 0.0;
   out_669132266250838920[59] = 0.0;
   out_669132266250838920[60] = 0.0;
   out_669132266250838920[61] = 0.0;
   out_669132266250838920[62] = 0.0;
   out_669132266250838920[63] = 0.0;
   out_669132266250838920[64] = 0.0;
   out_669132266250838920[65] = 0.0;
   out_669132266250838920[66] = 0.0;
   out_669132266250838920[67] = 0.0;
   out_669132266250838920[68] = 0.0;
   out_669132266250838920[69] = 0.0;
   out_669132266250838920[70] = 0.0;
   out_669132266250838920[71] = 0.0;
   out_669132266250838920[72] = 0.0;
   out_669132266250838920[73] = 0.0;
   out_669132266250838920[74] = 0.0;
   out_669132266250838920[75] = 0.0;
   out_669132266250838920[76] = 1.0;
   out_669132266250838920[77] = 0.0;
   out_669132266250838920[78] = 0.0;
   out_669132266250838920[79] = 0.0;
   out_669132266250838920[80] = 0.0;
   out_669132266250838920[81] = 0.0;
   out_669132266250838920[82] = 0.0;
   out_669132266250838920[83] = 0.0;
   out_669132266250838920[84] = 0.0;
   out_669132266250838920[85] = 0.0;
   out_669132266250838920[86] = 0.0;
   out_669132266250838920[87] = 0.0;
   out_669132266250838920[88] = 0.0;
   out_669132266250838920[89] = 0.0;
   out_669132266250838920[90] = 0.0;
   out_669132266250838920[91] = 0.0;
   out_669132266250838920[92] = 0.0;
   out_669132266250838920[93] = 0.0;
   out_669132266250838920[94] = 0.0;
   out_669132266250838920[95] = 1.0;
   out_669132266250838920[96] = 0.0;
   out_669132266250838920[97] = 0.0;
   out_669132266250838920[98] = 0.0;
   out_669132266250838920[99] = 0.0;
   out_669132266250838920[100] = 0.0;
   out_669132266250838920[101] = 0.0;
   out_669132266250838920[102] = 0.0;
   out_669132266250838920[103] = 0.0;
   out_669132266250838920[104] = 0.0;
   out_669132266250838920[105] = 0.0;
   out_669132266250838920[106] = 0.0;
   out_669132266250838920[107] = 0.0;
   out_669132266250838920[108] = 0.0;
   out_669132266250838920[109] = 0.0;
   out_669132266250838920[110] = 0.0;
   out_669132266250838920[111] = 0.0;
   out_669132266250838920[112] = 0.0;
   out_669132266250838920[113] = 0.0;
   out_669132266250838920[114] = 1.0;
   out_669132266250838920[115] = 0.0;
   out_669132266250838920[116] = 0.0;
   out_669132266250838920[117] = 0.0;
   out_669132266250838920[118] = 0.0;
   out_669132266250838920[119] = 0.0;
   out_669132266250838920[120] = 0.0;
   out_669132266250838920[121] = 0.0;
   out_669132266250838920[122] = 0.0;
   out_669132266250838920[123] = 0.0;
   out_669132266250838920[124] = 0.0;
   out_669132266250838920[125] = 0.0;
   out_669132266250838920[126] = 0.0;
   out_669132266250838920[127] = 0.0;
   out_669132266250838920[128] = 0.0;
   out_669132266250838920[129] = 0.0;
   out_669132266250838920[130] = 0.0;
   out_669132266250838920[131] = 0.0;
   out_669132266250838920[132] = 0.0;
   out_669132266250838920[133] = 1.0;
   out_669132266250838920[134] = 0.0;
   out_669132266250838920[135] = 0.0;
   out_669132266250838920[136] = 0.0;
   out_669132266250838920[137] = 0.0;
   out_669132266250838920[138] = 0.0;
   out_669132266250838920[139] = 0.0;
   out_669132266250838920[140] = 0.0;
   out_669132266250838920[141] = 0.0;
   out_669132266250838920[142] = 0.0;
   out_669132266250838920[143] = 0.0;
   out_669132266250838920[144] = 0.0;
   out_669132266250838920[145] = 0.0;
   out_669132266250838920[146] = 0.0;
   out_669132266250838920[147] = 0.0;
   out_669132266250838920[148] = 0.0;
   out_669132266250838920[149] = 0.0;
   out_669132266250838920[150] = 0.0;
   out_669132266250838920[151] = 0.0;
   out_669132266250838920[152] = 1.0;
   out_669132266250838920[153] = 0.0;
   out_669132266250838920[154] = 0.0;
   out_669132266250838920[155] = 0.0;
   out_669132266250838920[156] = 0.0;
   out_669132266250838920[157] = 0.0;
   out_669132266250838920[158] = 0.0;
   out_669132266250838920[159] = 0.0;
   out_669132266250838920[160] = 0.0;
   out_669132266250838920[161] = 0.0;
   out_669132266250838920[162] = 0.0;
   out_669132266250838920[163] = 0.0;
   out_669132266250838920[164] = 0.0;
   out_669132266250838920[165] = 0.0;
   out_669132266250838920[166] = 0.0;
   out_669132266250838920[167] = 0.0;
   out_669132266250838920[168] = 0.0;
   out_669132266250838920[169] = 0.0;
   out_669132266250838920[170] = 0.0;
   out_669132266250838920[171] = 1.0;
   out_669132266250838920[172] = 0.0;
   out_669132266250838920[173] = 0.0;
   out_669132266250838920[174] = 0.0;
   out_669132266250838920[175] = 0.0;
   out_669132266250838920[176] = 0.0;
   out_669132266250838920[177] = 0.0;
   out_669132266250838920[178] = 0.0;
   out_669132266250838920[179] = 0.0;
   out_669132266250838920[180] = 0.0;
   out_669132266250838920[181] = 0.0;
   out_669132266250838920[182] = 0.0;
   out_669132266250838920[183] = 0.0;
   out_669132266250838920[184] = 0.0;
   out_669132266250838920[185] = 0.0;
   out_669132266250838920[186] = 0.0;
   out_669132266250838920[187] = 0.0;
   out_669132266250838920[188] = 0.0;
   out_669132266250838920[189] = 0.0;
   out_669132266250838920[190] = 1.0;
   out_669132266250838920[191] = 0.0;
   out_669132266250838920[192] = 0.0;
   out_669132266250838920[193] = 0.0;
   out_669132266250838920[194] = 0.0;
   out_669132266250838920[195] = 0.0;
   out_669132266250838920[196] = 0.0;
   out_669132266250838920[197] = 0.0;
   out_669132266250838920[198] = 0.0;
   out_669132266250838920[199] = 0.0;
   out_669132266250838920[200] = 0.0;
   out_669132266250838920[201] = 0.0;
   out_669132266250838920[202] = 0.0;
   out_669132266250838920[203] = 0.0;
   out_669132266250838920[204] = 0.0;
   out_669132266250838920[205] = 0.0;
   out_669132266250838920[206] = 0.0;
   out_669132266250838920[207] = 0.0;
   out_669132266250838920[208] = 0.0;
   out_669132266250838920[209] = 1.0;
   out_669132266250838920[210] = 0.0;
   out_669132266250838920[211] = 0.0;
   out_669132266250838920[212] = 0.0;
   out_669132266250838920[213] = 0.0;
   out_669132266250838920[214] = 0.0;
   out_669132266250838920[215] = 0.0;
   out_669132266250838920[216] = 0.0;
   out_669132266250838920[217] = 0.0;
   out_669132266250838920[218] = 0.0;
   out_669132266250838920[219] = 0.0;
   out_669132266250838920[220] = 0.0;
   out_669132266250838920[221] = 0.0;
   out_669132266250838920[222] = 0.0;
   out_669132266250838920[223] = 0.0;
   out_669132266250838920[224] = 0.0;
   out_669132266250838920[225] = 0.0;
   out_669132266250838920[226] = 0.0;
   out_669132266250838920[227] = 0.0;
   out_669132266250838920[228] = 1.0;
   out_669132266250838920[229] = 0.0;
   out_669132266250838920[230] = 0.0;
   out_669132266250838920[231] = 0.0;
   out_669132266250838920[232] = 0.0;
   out_669132266250838920[233] = 0.0;
   out_669132266250838920[234] = 0.0;
   out_669132266250838920[235] = 0.0;
   out_669132266250838920[236] = 0.0;
   out_669132266250838920[237] = 0.0;
   out_669132266250838920[238] = 0.0;
   out_669132266250838920[239] = 0.0;
   out_669132266250838920[240] = 0.0;
   out_669132266250838920[241] = 0.0;
   out_669132266250838920[242] = 0.0;
   out_669132266250838920[243] = 0.0;
   out_669132266250838920[244] = 0.0;
   out_669132266250838920[245] = 0.0;
   out_669132266250838920[246] = 0.0;
   out_669132266250838920[247] = 1.0;
   out_669132266250838920[248] = 0.0;
   out_669132266250838920[249] = 0.0;
   out_669132266250838920[250] = 0.0;
   out_669132266250838920[251] = 0.0;
   out_669132266250838920[252] = 0.0;
   out_669132266250838920[253] = 0.0;
   out_669132266250838920[254] = 0.0;
   out_669132266250838920[255] = 0.0;
   out_669132266250838920[256] = 0.0;
   out_669132266250838920[257] = 0.0;
   out_669132266250838920[258] = 0.0;
   out_669132266250838920[259] = 0.0;
   out_669132266250838920[260] = 0.0;
   out_669132266250838920[261] = 0.0;
   out_669132266250838920[262] = 0.0;
   out_669132266250838920[263] = 0.0;
   out_669132266250838920[264] = 0.0;
   out_669132266250838920[265] = 0.0;
   out_669132266250838920[266] = 1.0;
   out_669132266250838920[267] = 0.0;
   out_669132266250838920[268] = 0.0;
   out_669132266250838920[269] = 0.0;
   out_669132266250838920[270] = 0.0;
   out_669132266250838920[271] = 0.0;
   out_669132266250838920[272] = 0.0;
   out_669132266250838920[273] = 0.0;
   out_669132266250838920[274] = 0.0;
   out_669132266250838920[275] = 0.0;
   out_669132266250838920[276] = 0.0;
   out_669132266250838920[277] = 0.0;
   out_669132266250838920[278] = 0.0;
   out_669132266250838920[279] = 0.0;
   out_669132266250838920[280] = 0.0;
   out_669132266250838920[281] = 0.0;
   out_669132266250838920[282] = 0.0;
   out_669132266250838920[283] = 0.0;
   out_669132266250838920[284] = 0.0;
   out_669132266250838920[285] = 1.0;
   out_669132266250838920[286] = 0.0;
   out_669132266250838920[287] = 0.0;
   out_669132266250838920[288] = 0.0;
   out_669132266250838920[289] = 0.0;
   out_669132266250838920[290] = 0.0;
   out_669132266250838920[291] = 0.0;
   out_669132266250838920[292] = 0.0;
   out_669132266250838920[293] = 0.0;
   out_669132266250838920[294] = 0.0;
   out_669132266250838920[295] = 0.0;
   out_669132266250838920[296] = 0.0;
   out_669132266250838920[297] = 0.0;
   out_669132266250838920[298] = 0.0;
   out_669132266250838920[299] = 0.0;
   out_669132266250838920[300] = 0.0;
   out_669132266250838920[301] = 0.0;
   out_669132266250838920[302] = 0.0;
   out_669132266250838920[303] = 0.0;
   out_669132266250838920[304] = 1.0;
   out_669132266250838920[305] = 0.0;
   out_669132266250838920[306] = 0.0;
   out_669132266250838920[307] = 0.0;
   out_669132266250838920[308] = 0.0;
   out_669132266250838920[309] = 0.0;
   out_669132266250838920[310] = 0.0;
   out_669132266250838920[311] = 0.0;
   out_669132266250838920[312] = 0.0;
   out_669132266250838920[313] = 0.0;
   out_669132266250838920[314] = 0.0;
   out_669132266250838920[315] = 0.0;
   out_669132266250838920[316] = 0.0;
   out_669132266250838920[317] = 0.0;
   out_669132266250838920[318] = 0.0;
   out_669132266250838920[319] = 0.0;
   out_669132266250838920[320] = 0.0;
   out_669132266250838920[321] = 0.0;
   out_669132266250838920[322] = 0.0;
   out_669132266250838920[323] = 1.0;
}
void f_fun(double *state, double dt, double *out_2453325834672773498) {
   out_2453325834672773498[0] = atan2((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), -(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]));
   out_2453325834672773498[1] = asin(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]));
   out_2453325834672773498[2] = atan2(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), -(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]));
   out_2453325834672773498[3] = dt*state[12] + state[3];
   out_2453325834672773498[4] = dt*state[13] + state[4];
   out_2453325834672773498[5] = dt*state[14] + state[5];
   out_2453325834672773498[6] = state[6];
   out_2453325834672773498[7] = state[7];
   out_2453325834672773498[8] = state[8];
   out_2453325834672773498[9] = state[9];
   out_2453325834672773498[10] = state[10];
   out_2453325834672773498[11] = state[11];
   out_2453325834672773498[12] = state[12];
   out_2453325834672773498[13] = state[13];
   out_2453325834672773498[14] = state[14];
   out_2453325834672773498[15] = state[15];
   out_2453325834672773498[16] = state[16];
   out_2453325834672773498[17] = state[17];
}
void F_fun(double *state, double dt, double *out_4549377960337024196) {
   out_4549377960337024196[0] = ((-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*cos(state[0])*cos(state[1]) - sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*cos(state[0])*cos(state[1]) - sin(dt*state[6])*sin(state[0])*cos(dt*state[7])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4549377960337024196[1] = ((-sin(dt*state[6])*sin(dt*state[8]) - sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*cos(state[1]) - (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*sin(state[1]) - sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(state[0]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*sin(state[1]) + (-sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) + sin(dt*state[8])*cos(dt*state[6]))*cos(state[1]) - sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(state[0]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4549377960337024196[2] = 0;
   out_4549377960337024196[3] = 0;
   out_4549377960337024196[4] = 0;
   out_4549377960337024196[5] = 0;
   out_4549377960337024196[6] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(dt*cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) - dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4549377960337024196[7] = (-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[6])*sin(dt*state[7])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[6])*sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) - dt*sin(dt*state[6])*sin(state[1])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + (-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))*(-dt*sin(dt*state[7])*cos(dt*state[6])*cos(state[0])*cos(state[1]) + dt*sin(dt*state[8])*sin(state[0])*cos(dt*state[6])*cos(dt*state[7])*cos(state[1]) - dt*sin(state[1])*cos(dt*state[6])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4549377960337024196[8] = ((dt*sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + dt*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (dt*sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]))*(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2)) + ((dt*sin(dt*state[6])*sin(dt*state[8]) + dt*sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (-dt*sin(dt*state[6])*cos(dt*state[8]) + dt*sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]))*(-(sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) + (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) - sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/(pow(-(sin(dt*state[6])*sin(dt*state[8]) + sin(dt*state[7])*cos(dt*state[6])*cos(dt*state[8]))*sin(state[1]) + (-sin(dt*state[6])*cos(dt*state[8]) + sin(dt*state[7])*sin(dt*state[8])*cos(dt*state[6]))*sin(state[0])*cos(state[1]) + cos(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2) + pow((sin(dt*state[6])*sin(dt*state[7])*sin(dt*state[8]) + cos(dt*state[6])*cos(dt*state[8]))*sin(state[0])*cos(state[1]) - (sin(dt*state[6])*sin(dt*state[7])*cos(dt*state[8]) - sin(dt*state[8])*cos(dt*state[6]))*sin(state[1]) + sin(dt*state[6])*cos(dt*state[7])*cos(state[0])*cos(state[1]), 2));
   out_4549377960337024196[9] = 0;
   out_4549377960337024196[10] = 0;
   out_4549377960337024196[11] = 0;
   out_4549377960337024196[12] = 0;
   out_4549377960337024196[13] = 0;
   out_4549377960337024196[14] = 0;
   out_4549377960337024196[15] = 0;
   out_4549377960337024196[16] = 0;
   out_4549377960337024196[17] = 0;
   out_4549377960337024196[18] = (-sin(dt*state[7])*sin(state[0])*cos(state[1]) - sin(dt*state[8])*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4549377960337024196[19] = (-sin(dt*state[7])*sin(state[1])*cos(state[0]) + sin(dt*state[8])*sin(state[0])*sin(state[1])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4549377960337024196[20] = 0;
   out_4549377960337024196[21] = 0;
   out_4549377960337024196[22] = 0;
   out_4549377960337024196[23] = 0;
   out_4549377960337024196[24] = 0;
   out_4549377960337024196[25] = (dt*sin(dt*state[7])*sin(dt*state[8])*sin(state[0])*cos(state[1]) - dt*sin(dt*state[7])*sin(state[1])*cos(dt*state[8]) + dt*cos(dt*state[7])*cos(state[0])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4549377960337024196[26] = (-dt*sin(dt*state[8])*sin(state[1])*cos(dt*state[7]) - dt*sin(state[0])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/sqrt(1 - pow(sin(dt*state[7])*cos(state[0])*cos(state[1]) - sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1]) + sin(state[1])*cos(dt*state[7])*cos(dt*state[8]), 2));
   out_4549377960337024196[27] = 0;
   out_4549377960337024196[28] = 0;
   out_4549377960337024196[29] = 0;
   out_4549377960337024196[30] = 0;
   out_4549377960337024196[31] = 0;
   out_4549377960337024196[32] = 0;
   out_4549377960337024196[33] = 0;
   out_4549377960337024196[34] = 0;
   out_4549377960337024196[35] = 0;
   out_4549377960337024196[36] = ((sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4549377960337024196[37] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-sin(dt*state[7])*sin(state[2])*cos(state[0])*cos(state[1]) + sin(dt*state[8])*sin(state[0])*sin(state[2])*cos(dt*state[7])*cos(state[1]) - sin(state[1])*sin(state[2])*cos(dt*state[7])*cos(dt*state[8]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(-sin(dt*state[7])*cos(state[0])*cos(state[1])*cos(state[2]) + sin(dt*state[8])*sin(state[0])*cos(dt*state[7])*cos(state[1])*cos(state[2]) - sin(state[1])*cos(dt*state[7])*cos(dt*state[8])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4549377960337024196[38] = ((-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (-sin(state[0])*sin(state[1])*sin(state[2]) - cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4549377960337024196[39] = 0;
   out_4549377960337024196[40] = 0;
   out_4549377960337024196[41] = 0;
   out_4549377960337024196[42] = 0;
   out_4549377960337024196[43] = (-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))*(dt*(sin(state[0])*cos(state[2]) - sin(state[1])*sin(state[2])*cos(state[0]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*sin(state[2])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + ((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))*(dt*(-sin(state[0])*sin(state[2]) - sin(state[1])*cos(state[0])*cos(state[2]))*cos(dt*state[7]) - dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[7])*sin(dt*state[8]) - dt*sin(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4549377960337024196[44] = (dt*(sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*sin(state[2])*cos(dt*state[7])*cos(state[1]))*(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2)) + (dt*(sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*cos(dt*state[7])*cos(dt*state[8]) - dt*sin(dt*state[8])*cos(dt*state[7])*cos(state[1])*cos(state[2]))*((-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) - (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) - sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]))/(pow(-(sin(state[0])*sin(state[2]) + sin(state[1])*cos(state[0])*cos(state[2]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*cos(state[2]) - sin(state[2])*cos(state[0]))*sin(dt*state[8])*cos(dt*state[7]) + cos(dt*state[7])*cos(dt*state[8])*cos(state[1])*cos(state[2]), 2) + pow(-(-sin(state[0])*cos(state[2]) + sin(state[1])*sin(state[2])*cos(state[0]))*sin(dt*state[7]) + (sin(state[0])*sin(state[1])*sin(state[2]) + cos(state[0])*cos(state[2]))*sin(dt*state[8])*cos(dt*state[7]) + sin(state[2])*cos(dt*state[7])*cos(dt*state[8])*cos(state[1]), 2));
   out_4549377960337024196[45] = 0;
   out_4549377960337024196[46] = 0;
   out_4549377960337024196[47] = 0;
   out_4549377960337024196[48] = 0;
   out_4549377960337024196[49] = 0;
   out_4549377960337024196[50] = 0;
   out_4549377960337024196[51] = 0;
   out_4549377960337024196[52] = 0;
   out_4549377960337024196[53] = 0;
   out_4549377960337024196[54] = 0;
   out_4549377960337024196[55] = 0;
   out_4549377960337024196[56] = 0;
   out_4549377960337024196[57] = 1;
   out_4549377960337024196[58] = 0;
   out_4549377960337024196[59] = 0;
   out_4549377960337024196[60] = 0;
   out_4549377960337024196[61] = 0;
   out_4549377960337024196[62] = 0;
   out_4549377960337024196[63] = 0;
   out_4549377960337024196[64] = 0;
   out_4549377960337024196[65] = 0;
   out_4549377960337024196[66] = dt;
   out_4549377960337024196[67] = 0;
   out_4549377960337024196[68] = 0;
   out_4549377960337024196[69] = 0;
   out_4549377960337024196[70] = 0;
   out_4549377960337024196[71] = 0;
   out_4549377960337024196[72] = 0;
   out_4549377960337024196[73] = 0;
   out_4549377960337024196[74] = 0;
   out_4549377960337024196[75] = 0;
   out_4549377960337024196[76] = 1;
   out_4549377960337024196[77] = 0;
   out_4549377960337024196[78] = 0;
   out_4549377960337024196[79] = 0;
   out_4549377960337024196[80] = 0;
   out_4549377960337024196[81] = 0;
   out_4549377960337024196[82] = 0;
   out_4549377960337024196[83] = 0;
   out_4549377960337024196[84] = 0;
   out_4549377960337024196[85] = dt;
   out_4549377960337024196[86] = 0;
   out_4549377960337024196[87] = 0;
   out_4549377960337024196[88] = 0;
   out_4549377960337024196[89] = 0;
   out_4549377960337024196[90] = 0;
   out_4549377960337024196[91] = 0;
   out_4549377960337024196[92] = 0;
   out_4549377960337024196[93] = 0;
   out_4549377960337024196[94] = 0;
   out_4549377960337024196[95] = 1;
   out_4549377960337024196[96] = 0;
   out_4549377960337024196[97] = 0;
   out_4549377960337024196[98] = 0;
   out_4549377960337024196[99] = 0;
   out_4549377960337024196[100] = 0;
   out_4549377960337024196[101] = 0;
   out_4549377960337024196[102] = 0;
   out_4549377960337024196[103] = 0;
   out_4549377960337024196[104] = dt;
   out_4549377960337024196[105] = 0;
   out_4549377960337024196[106] = 0;
   out_4549377960337024196[107] = 0;
   out_4549377960337024196[108] = 0;
   out_4549377960337024196[109] = 0;
   out_4549377960337024196[110] = 0;
   out_4549377960337024196[111] = 0;
   out_4549377960337024196[112] = 0;
   out_4549377960337024196[113] = 0;
   out_4549377960337024196[114] = 1;
   out_4549377960337024196[115] = 0;
   out_4549377960337024196[116] = 0;
   out_4549377960337024196[117] = 0;
   out_4549377960337024196[118] = 0;
   out_4549377960337024196[119] = 0;
   out_4549377960337024196[120] = 0;
   out_4549377960337024196[121] = 0;
   out_4549377960337024196[122] = 0;
   out_4549377960337024196[123] = 0;
   out_4549377960337024196[124] = 0;
   out_4549377960337024196[125] = 0;
   out_4549377960337024196[126] = 0;
   out_4549377960337024196[127] = 0;
   out_4549377960337024196[128] = 0;
   out_4549377960337024196[129] = 0;
   out_4549377960337024196[130] = 0;
   out_4549377960337024196[131] = 0;
   out_4549377960337024196[132] = 0;
   out_4549377960337024196[133] = 1;
   out_4549377960337024196[134] = 0;
   out_4549377960337024196[135] = 0;
   out_4549377960337024196[136] = 0;
   out_4549377960337024196[137] = 0;
   out_4549377960337024196[138] = 0;
   out_4549377960337024196[139] = 0;
   out_4549377960337024196[140] = 0;
   out_4549377960337024196[141] = 0;
   out_4549377960337024196[142] = 0;
   out_4549377960337024196[143] = 0;
   out_4549377960337024196[144] = 0;
   out_4549377960337024196[145] = 0;
   out_4549377960337024196[146] = 0;
   out_4549377960337024196[147] = 0;
   out_4549377960337024196[148] = 0;
   out_4549377960337024196[149] = 0;
   out_4549377960337024196[150] = 0;
   out_4549377960337024196[151] = 0;
   out_4549377960337024196[152] = 1;
   out_4549377960337024196[153] = 0;
   out_4549377960337024196[154] = 0;
   out_4549377960337024196[155] = 0;
   out_4549377960337024196[156] = 0;
   out_4549377960337024196[157] = 0;
   out_4549377960337024196[158] = 0;
   out_4549377960337024196[159] = 0;
   out_4549377960337024196[160] = 0;
   out_4549377960337024196[161] = 0;
   out_4549377960337024196[162] = 0;
   out_4549377960337024196[163] = 0;
   out_4549377960337024196[164] = 0;
   out_4549377960337024196[165] = 0;
   out_4549377960337024196[166] = 0;
   out_4549377960337024196[167] = 0;
   out_4549377960337024196[168] = 0;
   out_4549377960337024196[169] = 0;
   out_4549377960337024196[170] = 0;
   out_4549377960337024196[171] = 1;
   out_4549377960337024196[172] = 0;
   out_4549377960337024196[173] = 0;
   out_4549377960337024196[174] = 0;
   out_4549377960337024196[175] = 0;
   out_4549377960337024196[176] = 0;
   out_4549377960337024196[177] = 0;
   out_4549377960337024196[178] = 0;
   out_4549377960337024196[179] = 0;
   out_4549377960337024196[180] = 0;
   out_4549377960337024196[181] = 0;
   out_4549377960337024196[182] = 0;
   out_4549377960337024196[183] = 0;
   out_4549377960337024196[184] = 0;
   out_4549377960337024196[185] = 0;
   out_4549377960337024196[186] = 0;
   out_4549377960337024196[187] = 0;
   out_4549377960337024196[188] = 0;
   out_4549377960337024196[189] = 0;
   out_4549377960337024196[190] = 1;
   out_4549377960337024196[191] = 0;
   out_4549377960337024196[192] = 0;
   out_4549377960337024196[193] = 0;
   out_4549377960337024196[194] = 0;
   out_4549377960337024196[195] = 0;
   out_4549377960337024196[196] = 0;
   out_4549377960337024196[197] = 0;
   out_4549377960337024196[198] = 0;
   out_4549377960337024196[199] = 0;
   out_4549377960337024196[200] = 0;
   out_4549377960337024196[201] = 0;
   out_4549377960337024196[202] = 0;
   out_4549377960337024196[203] = 0;
   out_4549377960337024196[204] = 0;
   out_4549377960337024196[205] = 0;
   out_4549377960337024196[206] = 0;
   out_4549377960337024196[207] = 0;
   out_4549377960337024196[208] = 0;
   out_4549377960337024196[209] = 1;
   out_4549377960337024196[210] = 0;
   out_4549377960337024196[211] = 0;
   out_4549377960337024196[212] = 0;
   out_4549377960337024196[213] = 0;
   out_4549377960337024196[214] = 0;
   out_4549377960337024196[215] = 0;
   out_4549377960337024196[216] = 0;
   out_4549377960337024196[217] = 0;
   out_4549377960337024196[218] = 0;
   out_4549377960337024196[219] = 0;
   out_4549377960337024196[220] = 0;
   out_4549377960337024196[221] = 0;
   out_4549377960337024196[222] = 0;
   out_4549377960337024196[223] = 0;
   out_4549377960337024196[224] = 0;
   out_4549377960337024196[225] = 0;
   out_4549377960337024196[226] = 0;
   out_4549377960337024196[227] = 0;
   out_4549377960337024196[228] = 1;
   out_4549377960337024196[229] = 0;
   out_4549377960337024196[230] = 0;
   out_4549377960337024196[231] = 0;
   out_4549377960337024196[232] = 0;
   out_4549377960337024196[233] = 0;
   out_4549377960337024196[234] = 0;
   out_4549377960337024196[235] = 0;
   out_4549377960337024196[236] = 0;
   out_4549377960337024196[237] = 0;
   out_4549377960337024196[238] = 0;
   out_4549377960337024196[239] = 0;
   out_4549377960337024196[240] = 0;
   out_4549377960337024196[241] = 0;
   out_4549377960337024196[242] = 0;
   out_4549377960337024196[243] = 0;
   out_4549377960337024196[244] = 0;
   out_4549377960337024196[245] = 0;
   out_4549377960337024196[246] = 0;
   out_4549377960337024196[247] = 1;
   out_4549377960337024196[248] = 0;
   out_4549377960337024196[249] = 0;
   out_4549377960337024196[250] = 0;
   out_4549377960337024196[251] = 0;
   out_4549377960337024196[252] = 0;
   out_4549377960337024196[253] = 0;
   out_4549377960337024196[254] = 0;
   out_4549377960337024196[255] = 0;
   out_4549377960337024196[256] = 0;
   out_4549377960337024196[257] = 0;
   out_4549377960337024196[258] = 0;
   out_4549377960337024196[259] = 0;
   out_4549377960337024196[260] = 0;
   out_4549377960337024196[261] = 0;
   out_4549377960337024196[262] = 0;
   out_4549377960337024196[263] = 0;
   out_4549377960337024196[264] = 0;
   out_4549377960337024196[265] = 0;
   out_4549377960337024196[266] = 1;
   out_4549377960337024196[267] = 0;
   out_4549377960337024196[268] = 0;
   out_4549377960337024196[269] = 0;
   out_4549377960337024196[270] = 0;
   out_4549377960337024196[271] = 0;
   out_4549377960337024196[272] = 0;
   out_4549377960337024196[273] = 0;
   out_4549377960337024196[274] = 0;
   out_4549377960337024196[275] = 0;
   out_4549377960337024196[276] = 0;
   out_4549377960337024196[277] = 0;
   out_4549377960337024196[278] = 0;
   out_4549377960337024196[279] = 0;
   out_4549377960337024196[280] = 0;
   out_4549377960337024196[281] = 0;
   out_4549377960337024196[282] = 0;
   out_4549377960337024196[283] = 0;
   out_4549377960337024196[284] = 0;
   out_4549377960337024196[285] = 1;
   out_4549377960337024196[286] = 0;
   out_4549377960337024196[287] = 0;
   out_4549377960337024196[288] = 0;
   out_4549377960337024196[289] = 0;
   out_4549377960337024196[290] = 0;
   out_4549377960337024196[291] = 0;
   out_4549377960337024196[292] = 0;
   out_4549377960337024196[293] = 0;
   out_4549377960337024196[294] = 0;
   out_4549377960337024196[295] = 0;
   out_4549377960337024196[296] = 0;
   out_4549377960337024196[297] = 0;
   out_4549377960337024196[298] = 0;
   out_4549377960337024196[299] = 0;
   out_4549377960337024196[300] = 0;
   out_4549377960337024196[301] = 0;
   out_4549377960337024196[302] = 0;
   out_4549377960337024196[303] = 0;
   out_4549377960337024196[304] = 1;
   out_4549377960337024196[305] = 0;
   out_4549377960337024196[306] = 0;
   out_4549377960337024196[307] = 0;
   out_4549377960337024196[308] = 0;
   out_4549377960337024196[309] = 0;
   out_4549377960337024196[310] = 0;
   out_4549377960337024196[311] = 0;
   out_4549377960337024196[312] = 0;
   out_4549377960337024196[313] = 0;
   out_4549377960337024196[314] = 0;
   out_4549377960337024196[315] = 0;
   out_4549377960337024196[316] = 0;
   out_4549377960337024196[317] = 0;
   out_4549377960337024196[318] = 0;
   out_4549377960337024196[319] = 0;
   out_4549377960337024196[320] = 0;
   out_4549377960337024196[321] = 0;
   out_4549377960337024196[322] = 0;
   out_4549377960337024196[323] = 1;
}
void h_4(double *state, double *unused, double *out_8011155634050191369) {
   out_8011155634050191369[0] = state[6] + state[9];
   out_8011155634050191369[1] = state[7] + state[10];
   out_8011155634050191369[2] = state[8] + state[11];
}
void H_4(double *state, double *unused, double *out_6517214073002797641) {
   out_6517214073002797641[0] = 0;
   out_6517214073002797641[1] = 0;
   out_6517214073002797641[2] = 0;
   out_6517214073002797641[3] = 0;
   out_6517214073002797641[4] = 0;
   out_6517214073002797641[5] = 0;
   out_6517214073002797641[6] = 1;
   out_6517214073002797641[7] = 0;
   out_6517214073002797641[8] = 0;
   out_6517214073002797641[9] = 1;
   out_6517214073002797641[10] = 0;
   out_6517214073002797641[11] = 0;
   out_6517214073002797641[12] = 0;
   out_6517214073002797641[13] = 0;
   out_6517214073002797641[14] = 0;
   out_6517214073002797641[15] = 0;
   out_6517214073002797641[16] = 0;
   out_6517214073002797641[17] = 0;
   out_6517214073002797641[18] = 0;
   out_6517214073002797641[19] = 0;
   out_6517214073002797641[20] = 0;
   out_6517214073002797641[21] = 0;
   out_6517214073002797641[22] = 0;
   out_6517214073002797641[23] = 0;
   out_6517214073002797641[24] = 0;
   out_6517214073002797641[25] = 1;
   out_6517214073002797641[26] = 0;
   out_6517214073002797641[27] = 0;
   out_6517214073002797641[28] = 1;
   out_6517214073002797641[29] = 0;
   out_6517214073002797641[30] = 0;
   out_6517214073002797641[31] = 0;
   out_6517214073002797641[32] = 0;
   out_6517214073002797641[33] = 0;
   out_6517214073002797641[34] = 0;
   out_6517214073002797641[35] = 0;
   out_6517214073002797641[36] = 0;
   out_6517214073002797641[37] = 0;
   out_6517214073002797641[38] = 0;
   out_6517214073002797641[39] = 0;
   out_6517214073002797641[40] = 0;
   out_6517214073002797641[41] = 0;
   out_6517214073002797641[42] = 0;
   out_6517214073002797641[43] = 0;
   out_6517214073002797641[44] = 1;
   out_6517214073002797641[45] = 0;
   out_6517214073002797641[46] = 0;
   out_6517214073002797641[47] = 1;
   out_6517214073002797641[48] = 0;
   out_6517214073002797641[49] = 0;
   out_6517214073002797641[50] = 0;
   out_6517214073002797641[51] = 0;
   out_6517214073002797641[52] = 0;
   out_6517214073002797641[53] = 0;
}
void h_10(double *state, double *unused, double *out_4507811782309317926) {
   out_4507811782309317926[0] = 9.8100000000000005*sin(state[1]) - state[4]*state[8] + state[5]*state[7] + state[12] + state[15];
   out_4507811782309317926[1] = -9.8100000000000005*sin(state[0])*cos(state[1]) + state[3]*state[8] - state[5]*state[6] + state[13] + state[16];
   out_4507811782309317926[2] = -9.8100000000000005*cos(state[0])*cos(state[1]) - state[3]*state[7] + state[4]*state[6] + state[14] + state[17];
}
void H_10(double *state, double *unused, double *out_1413779313229349907) {
   out_1413779313229349907[0] = 0;
   out_1413779313229349907[1] = 9.8100000000000005*cos(state[1]);
   out_1413779313229349907[2] = 0;
   out_1413779313229349907[3] = 0;
   out_1413779313229349907[4] = -state[8];
   out_1413779313229349907[5] = state[7];
   out_1413779313229349907[6] = 0;
   out_1413779313229349907[7] = state[5];
   out_1413779313229349907[8] = -state[4];
   out_1413779313229349907[9] = 0;
   out_1413779313229349907[10] = 0;
   out_1413779313229349907[11] = 0;
   out_1413779313229349907[12] = 1;
   out_1413779313229349907[13] = 0;
   out_1413779313229349907[14] = 0;
   out_1413779313229349907[15] = 1;
   out_1413779313229349907[16] = 0;
   out_1413779313229349907[17] = 0;
   out_1413779313229349907[18] = -9.8100000000000005*cos(state[0])*cos(state[1]);
   out_1413779313229349907[19] = 9.8100000000000005*sin(state[0])*sin(state[1]);
   out_1413779313229349907[20] = 0;
   out_1413779313229349907[21] = state[8];
   out_1413779313229349907[22] = 0;
   out_1413779313229349907[23] = -state[6];
   out_1413779313229349907[24] = -state[5];
   out_1413779313229349907[25] = 0;
   out_1413779313229349907[26] = state[3];
   out_1413779313229349907[27] = 0;
   out_1413779313229349907[28] = 0;
   out_1413779313229349907[29] = 0;
   out_1413779313229349907[30] = 0;
   out_1413779313229349907[31] = 1;
   out_1413779313229349907[32] = 0;
   out_1413779313229349907[33] = 0;
   out_1413779313229349907[34] = 1;
   out_1413779313229349907[35] = 0;
   out_1413779313229349907[36] = 9.8100000000000005*sin(state[0])*cos(state[1]);
   out_1413779313229349907[37] = 9.8100000000000005*sin(state[1])*cos(state[0]);
   out_1413779313229349907[38] = 0;
   out_1413779313229349907[39] = -state[7];
   out_1413779313229349907[40] = state[6];
   out_1413779313229349907[41] = 0;
   out_1413779313229349907[42] = state[4];
   out_1413779313229349907[43] = -state[3];
   out_1413779313229349907[44] = 0;
   out_1413779313229349907[45] = 0;
   out_1413779313229349907[46] = 0;
   out_1413779313229349907[47] = 0;
   out_1413779313229349907[48] = 0;
   out_1413779313229349907[49] = 0;
   out_1413779313229349907[50] = 1;
   out_1413779313229349907[51] = 0;
   out_1413779313229349907[52] = 0;
   out_1413779313229349907[53] = 1;
}
void h_13(double *state, double *unused, double *out_231411476058046965) {
   out_231411476058046965[0] = state[3];
   out_231411476058046965[1] = state[4];
   out_231411476058046965[2] = state[5];
}
void H_13(double *state, double *unused, double *out_3304940247670464840) {
   out_3304940247670464840[0] = 0;
   out_3304940247670464840[1] = 0;
   out_3304940247670464840[2] = 0;
   out_3304940247670464840[3] = 1;
   out_3304940247670464840[4] = 0;
   out_3304940247670464840[5] = 0;
   out_3304940247670464840[6] = 0;
   out_3304940247670464840[7] = 0;
   out_3304940247670464840[8] = 0;
   out_3304940247670464840[9] = 0;
   out_3304940247670464840[10] = 0;
   out_3304940247670464840[11] = 0;
   out_3304940247670464840[12] = 0;
   out_3304940247670464840[13] = 0;
   out_3304940247670464840[14] = 0;
   out_3304940247670464840[15] = 0;
   out_3304940247670464840[16] = 0;
   out_3304940247670464840[17] = 0;
   out_3304940247670464840[18] = 0;
   out_3304940247670464840[19] = 0;
   out_3304940247670464840[20] = 0;
   out_3304940247670464840[21] = 0;
   out_3304940247670464840[22] = 1;
   out_3304940247670464840[23] = 0;
   out_3304940247670464840[24] = 0;
   out_3304940247670464840[25] = 0;
   out_3304940247670464840[26] = 0;
   out_3304940247670464840[27] = 0;
   out_3304940247670464840[28] = 0;
   out_3304940247670464840[29] = 0;
   out_3304940247670464840[30] = 0;
   out_3304940247670464840[31] = 0;
   out_3304940247670464840[32] = 0;
   out_3304940247670464840[33] = 0;
   out_3304940247670464840[34] = 0;
   out_3304940247670464840[35] = 0;
   out_3304940247670464840[36] = 0;
   out_3304940247670464840[37] = 0;
   out_3304940247670464840[38] = 0;
   out_3304940247670464840[39] = 0;
   out_3304940247670464840[40] = 0;
   out_3304940247670464840[41] = 1;
   out_3304940247670464840[42] = 0;
   out_3304940247670464840[43] = 0;
   out_3304940247670464840[44] = 0;
   out_3304940247670464840[45] = 0;
   out_3304940247670464840[46] = 0;
   out_3304940247670464840[47] = 0;
   out_3304940247670464840[48] = 0;
   out_3304940247670464840[49] = 0;
   out_3304940247670464840[50] = 0;
   out_3304940247670464840[51] = 0;
   out_3304940247670464840[52] = 0;
   out_3304940247670464840[53] = 0;
}
void h_14(double *state, double *unused, double *out_2922022349159013263) {
   out_2922022349159013263[0] = state[6];
   out_2922022349159013263[1] = state[7];
   out_2922022349159013263[2] = state[8];
}
void H_14(double *state, double *unused, double *out_2553973216663313112) {
   out_2553973216663313112[0] = 0;
   out_2553973216663313112[1] = 0;
   out_2553973216663313112[2] = 0;
   out_2553973216663313112[3] = 0;
   out_2553973216663313112[4] = 0;
   out_2553973216663313112[5] = 0;
   out_2553973216663313112[6] = 1;
   out_2553973216663313112[7] = 0;
   out_2553973216663313112[8] = 0;
   out_2553973216663313112[9] = 0;
   out_2553973216663313112[10] = 0;
   out_2553973216663313112[11] = 0;
   out_2553973216663313112[12] = 0;
   out_2553973216663313112[13] = 0;
   out_2553973216663313112[14] = 0;
   out_2553973216663313112[15] = 0;
   out_2553973216663313112[16] = 0;
   out_2553973216663313112[17] = 0;
   out_2553973216663313112[18] = 0;
   out_2553973216663313112[19] = 0;
   out_2553973216663313112[20] = 0;
   out_2553973216663313112[21] = 0;
   out_2553973216663313112[22] = 0;
   out_2553973216663313112[23] = 0;
   out_2553973216663313112[24] = 0;
   out_2553973216663313112[25] = 1;
   out_2553973216663313112[26] = 0;
   out_2553973216663313112[27] = 0;
   out_2553973216663313112[28] = 0;
   out_2553973216663313112[29] = 0;
   out_2553973216663313112[30] = 0;
   out_2553973216663313112[31] = 0;
   out_2553973216663313112[32] = 0;
   out_2553973216663313112[33] = 0;
   out_2553973216663313112[34] = 0;
   out_2553973216663313112[35] = 0;
   out_2553973216663313112[36] = 0;
   out_2553973216663313112[37] = 0;
   out_2553973216663313112[38] = 0;
   out_2553973216663313112[39] = 0;
   out_2553973216663313112[40] = 0;
   out_2553973216663313112[41] = 0;
   out_2553973216663313112[42] = 0;
   out_2553973216663313112[43] = 0;
   out_2553973216663313112[44] = 1;
   out_2553973216663313112[45] = 0;
   out_2553973216663313112[46] = 0;
   out_2553973216663313112[47] = 0;
   out_2553973216663313112[48] = 0;
   out_2553973216663313112[49] = 0;
   out_2553973216663313112[50] = 0;
   out_2553973216663313112[51] = 0;
   out_2553973216663313112[52] = 0;
   out_2553973216663313112[53] = 0;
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

void pose_update_4(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_4, H_4, NULL, in_z, in_R, in_ea, MAHA_THRESH_4);
}
void pose_update_10(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_10, H_10, NULL, in_z, in_R, in_ea, MAHA_THRESH_10);
}
void pose_update_13(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_13, H_13, NULL, in_z, in_R, in_ea, MAHA_THRESH_13);
}
void pose_update_14(double *in_x, double *in_P, double *in_z, double *in_R, double *in_ea) {
  update<3, 3, 0>(in_x, in_P, h_14, H_14, NULL, in_z, in_R, in_ea, MAHA_THRESH_14);
}
void pose_err_fun(double *nom_x, double *delta_x, double *out_5507604167430230215) {
  err_fun(nom_x, delta_x, out_5507604167430230215);
}
void pose_inv_err_fun(double *nom_x, double *true_x, double *out_585279772538072850) {
  inv_err_fun(nom_x, true_x, out_585279772538072850);
}
void pose_H_mod_fun(double *state, double *out_669132266250838920) {
  H_mod_fun(state, out_669132266250838920);
}
void pose_f_fun(double *state, double dt, double *out_2453325834672773498) {
  f_fun(state,  dt, out_2453325834672773498);
}
void pose_F_fun(double *state, double dt, double *out_4549377960337024196) {
  F_fun(state,  dt, out_4549377960337024196);
}
void pose_h_4(double *state, double *unused, double *out_8011155634050191369) {
  h_4(state, unused, out_8011155634050191369);
}
void pose_H_4(double *state, double *unused, double *out_6517214073002797641) {
  H_4(state, unused, out_6517214073002797641);
}
void pose_h_10(double *state, double *unused, double *out_4507811782309317926) {
  h_10(state, unused, out_4507811782309317926);
}
void pose_H_10(double *state, double *unused, double *out_1413779313229349907) {
  H_10(state, unused, out_1413779313229349907);
}
void pose_h_13(double *state, double *unused, double *out_231411476058046965) {
  h_13(state, unused, out_231411476058046965);
}
void pose_H_13(double *state, double *unused, double *out_3304940247670464840) {
  H_13(state, unused, out_3304940247670464840);
}
void pose_h_14(double *state, double *unused, double *out_2922022349159013263) {
  h_14(state, unused, out_2922022349159013263);
}
void pose_H_14(double *state, double *unused, double *out_2553973216663313112) {
  H_14(state, unused, out_2553973216663313112);
}
void pose_predict(double *in_x, double *in_P, double *in_Q, double dt) {
  predict(in_x, in_P, in_Q, dt);
}
}

const EKF pose = {
  .name = "pose",
  .kinds = { 4, 10, 13, 14 },
  .feature_kinds = {  },
  .f_fun = pose_f_fun,
  .F_fun = pose_F_fun,
  .err_fun = pose_err_fun,
  .inv_err_fun = pose_inv_err_fun,
  .H_mod_fun = pose_H_mod_fun,
  .predict = pose_predict,
  .hs = {
    { 4, pose_h_4 },
    { 10, pose_h_10 },
    { 13, pose_h_13 },
    { 14, pose_h_14 },
  },
  .Hs = {
    { 4, pose_H_4 },
    { 10, pose_H_10 },
    { 13, pose_H_13 },
    { 14, pose_H_14 },
  },
  .updates = {
    { 4, pose_update_4 },
    { 10, pose_update_10 },
    { 13, pose_update_13 },
    { 14, pose_update_14 },
  },
  .Hes = {
  },
  .sets = {
  },
  .extra_routines = {
  },
};

ekf_lib_init(pose)
