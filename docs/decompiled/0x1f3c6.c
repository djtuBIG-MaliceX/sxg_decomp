// sub_1F3C6 @ 0x1f3c6 size 0xcf4
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1F3C6(float a1, float a2, float a3, float a4, float a5, unsigned __int8 *a6)
{
  double v6; // st7
  double v7; // st6
  double v8; // st7
  double v9; // st7
  double v10; // st7
  double v11; // st7
  double v12; // st7
  double v14; // st5
  char v15; // c0
  char v16; // c2
  double v17; // st5
  double v18; // st6
  double v19; // st7
  double v20; // st7
  double v21; // st7
  double v22; // st7
  double v23; // st7
  double v24; // st7
  double v25; // st7
  double v26; // st6
  double v27; // st7
  double v28; // st7
  double v29; // st7
  double v30; // st7
  double v31; // st7
  double v32; // st7
  double v33; // st6
  double v34; // st6
  double v35; // st7
  double v36; // st7
  double v37; // st7
  double v38; // st7
  int v39; // eax
  double v40; // st7
  double v41; // st7
  int v42; // eax
  double v43; // st7
  double v44; // st7
  double v45; // st7
  double v46; // st7
  double v47; // st7
  double v48; // st7
  double v49; // st7
  double v50; // st7
  double v51; // st7
  double v52; // st7
  double v53; // st7
  double v54; // st7
  double v55; // st7
  double v56; // st7
  double v57; // st6
  char v59; // c0
  char v60; // c2
  double v61; // st6
  double v62; // st6
  double v64; // st7
  char v65; // c0
  char v66; // c2
  double v67; // st7
  double v68; // st7
  double v69; // st6
  double v70; // st5
  double v71; // st7
  double v72; // st7
  __int16 v73; // ax
  int v74; // ecx
  char v76; // c0
  char v77; // c2
  double v78; // st4
  double v79; // st4
  double v81; // st3
  char v82; // c0
  char v83; // c2
  double v84; // st3
  double v86; // st3
  char v87; // c0
  char v88; // c2
  double v89; // st3
  double v91; // st4
  char v92; // c0
  char v93; // c2
  double v94; // st4
  char v96; // c0
  char v97; // c2
  double v98; // st7
  double v99; // st7
  double v100; // st7
  double v101; // st6
  double v102; // st5
  double v103; // st6
  double v104; // st6
  double v105; // st6
  double v106; // st6
  double v107; // st5
  double v108; // st7
  double v109; // st7
  unsigned __int8 v111; // [esp-4h] [ebp-2Ch]
  unsigned __int8 *v112; // [esp+0h] [ebp-28h]
  float v113; // [esp+4h] [ebp-24h]
  float v114; // [esp+4h] [ebp-24h]
  float v115; // [esp+4h] [ebp-24h]
  float v116; // [esp+4h] [ebp-24h]
  float v117; // [esp+4h] [ebp-24h]
  float v118; // [esp+4h] [ebp-24h]
  float v119; // [esp+4h] [ebp-24h]
  float v120; // [esp+4h] [ebp-24h]
  float v121; // [esp+4h] [ebp-24h]
  float v122; // [esp+4h] [ebp-24h]
  float v123; // [esp+4h] [ebp-24h]
  float v124; // [esp+4h] [ebp-24h]
  float v125; // [esp+4h] [ebp-24h]
  float v126; // [esp+4h] [ebp-24h]
  float v127; // [esp+4h] [ebp-24h]
  float v128; // [esp+4h] [ebp-24h]
  float v129; // [esp+4h] [ebp-24h]
  float v130; // [esp+4h] [ebp-24h]
  float v131; // [esp+4h] [ebp-24h]
  float v132; // [esp+4h] [ebp-24h]
  float v133; // [esp+4h] [ebp-24h]
  float v134; // [esp+4h] [ebp-24h]
  float v135; // [esp+4h] [ebp-24h]
  float v136; // [esp+4h] [ebp-24h]
  float v137; // [esp+4h] [ebp-24h]
  float v138; // [esp+4h] [ebp-24h]
  float v139; // [esp+4h] [ebp-24h]
  float v140; // [esp+4h] [ebp-24h]
  float v141; // [esp+4h] [ebp-24h]
  float v142; // [esp+4h] [ebp-24h]
  float v143; // [esp+4h] [ebp-24h]
  float v144; // [esp+4h] [ebp-24h]
  float v145; // [esp+4h] [ebp-24h]
  float v146; // [esp+4h] [ebp-24h]
  float v147; // [esp+4h] [ebp-24h]
  float v148; // [esp+4h] [ebp-24h]
  float v149; // [esp+4h] [ebp-24h]
  float v150; // [esp+4h] [ebp-24h]
  float v151; // [esp+4h] [ebp-24h]
  float v152; // [esp+8h] [ebp-20h]
  float v153; // [esp+8h] [ebp-20h]
  float v154; // [esp+8h] [ebp-20h]
  float v155; // [esp+8h] [ebp-20h]
  float v156; // [esp+8h] [ebp-20h]
  float v157; // [esp+8h] [ebp-20h]
  float v158; // [esp+8h] [ebp-20h]
  float v159; // [esp+Ch] [ebp-1Ch]
  float v160; // [esp+Ch] [ebp-1Ch]
  float v161; // [esp+10h] [ebp-18h]
  float v162; // [esp+10h] [ebp-18h]
  float v163; // [esp+14h] [ebp-14h]
  float v164; // [esp+14h] [ebp-14h]
  float v165; // [esp+14h] [ebp-14h]
  float v166; // [esp+14h] [ebp-14h]
  float v167; // [esp+14h] [ebp-14h]
  float v168; // [esp+14h] [ebp-14h]
  float v169; // [esp+14h] [ebp-14h]
  float v170; // [esp+14h] [ebp-14h]
  float v171; // [esp+14h] [ebp-14h]
  float v172; // [esp+18h] [ebp-10h]
  float v173; // [esp+18h] [ebp-10h]
  float v174; // [esp+18h] [ebp-10h]
  float v175; // [esp+1Ch] [ebp-Ch]
  float v176; // [esp+1Ch] [ebp-Ch]
  float v177; // [esp+20h] [ebp-8h]
  float v178; // [esp+20h] [ebp-8h]
  float v179; // [esp+20h] [ebp-8h]
  float v180; // [esp+20h] [ebp-8h]
  float v181; // [esp+20h] [ebp-8h]
  float v182; // [esp+24h] [ebp-4h]
  float v183; // [esp+24h] [ebp-4h]
  float v184; // [esp+24h] [ebp-4h]
  float v185; // [esp+30h] [ebp+8h]
  float v186; // [esp+30h] [ebp+8h]
  float v187; // [esp+34h] [ebp+Ch]
  float v188; // [esp+34h] [ebp+Ch]
  float v189; // [esp+34h] [ebp+Ch]
  float v190; // [esp+34h] [ebp+Ch]
  float v191; // [esp+34h] [ebp+Ch]
  float v192; // [esp+34h] [ebp+Ch]
  float v193; // [esp+34h] [ebp+Ch]
  float v194; // [esp+34h] [ebp+Ch]
  float v195; // [esp+38h] [ebp+10h]
  float v196; // [esp+38h] [ebp+10h]
  float v197; // [esp+38h] [ebp+10h]
  float v198; // [esp+38h] [ebp+10h]
  float v199; // [esp+38h] [ebp+10h]
  float v200; // [esp+38h] [ebp+10h]
  float v201; // [esp+3Ch] [ebp+14h]
  float v202; // [esp+3Ch] [ebp+14h]
  float v203; // [esp+3Ch] [ebp+14h]
  float v204; // [esp+3Ch] [ebp+14h]
  float v205; // [esp+3Ch] [ebp+14h]
  float v206; // [esp+3Ch] [ebp+14h]
  float v207; // [esp+3Ch] [ebp+14h]
  float v208; // [esp+3Ch] [ebp+14h]
  float v209; // [esp+40h] [ebp+18h]
  float v210; // [esp+40h] [ebp+18h]
  float v211; // [esp+40h] [ebp+18h]
  float v212; // [esp+40h] [ebp+18h]

  switch ( byte_CBB90 )
  {
    case 0:
      v6 = flt_4C4E8[LOBYTE(a3)];
      goto LABEL_9;
    case 1:
      v6 = flt_4C5E0[LOBYTE(a3)];
      goto LABEL_9;
    case 2:
      v6 = flt_4C6D8[LOBYTE(a3)];
      goto LABEL_9;
    case 3:
      v6 = flt_4C7D0[LOBYTE(a3)];
LABEL_9:
      v161 = v6;
      goto LABEL_11;
    default:
      break;
  }
  v6 = v161;
LABEL_11:
  switch ( LOBYTE(a2) )
  {
    case 0:
      v7 = flt_4C7F8[LOBYTE(a4)];
      v201 = 0.0;
      v175 = 0.0;
      v195 = v6 + 1.0;
      v113 = v7 * v6;
      sub_27FDC(v113, v195);
      v209 = v6;
      v182 = v6;
      goto LABEL_13;
    case 1:
      v187 = flt_4C7F8[LOBYTE(a4)];
      v201 = 0.0;
      v175 = 0.0;
      v195 = v6 + 1.0;
      sub_27FDC(v187, v195);
      v182 = v187;
      v209 = -v187;
LABEL_13:
      v152 = v195;
      v8 = 1.0;
      goto LABEL_29;
    case 2:
    case 0x12:
    case 0x13:
      if ( LOBYTE(a4) < 0x40u )
      {
        v177 = v6 * *((float *)&unk_4C9F8 - LOBYTE(a4));
      }
      else
      {
        v177 = v6;
        v6 = v6 * flt_4C7F8[LOBYTE(a4)];
      }
      v163 = v6;
      v201 = 0.0;
      v175 = 0.0;
      v196 = v177 + 1.0;
      v9 = v163 + 1.0;
      v114 = v9;
      sub_27FDC(v114, v196);
      v182 = v9;
      v10 = v163 - 1.0;
      v115 = v10;
      sub_27FDC(v115, v196);
      v209 = v10;
      v11 = 1.0 - v177;
      v116 = v11;
      sub_27FDC(v116, v196);
      v172 = v11;
      if ( LOBYTE(a2) == 18 || LOBYTE(a2) == 19 )
      {
        v182 = v182 * 1.4142f;
        v209 = v209 * 1.4142f;
      }
      goto LABEL_21;
    case 3:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
      v18 = 1.0;
      if ( LOBYTE(a4) < 0x40u )
      {
        v178 = *((float *)&unk_4C9F8 - LOBYTE(a4));
      }
      else
      {
        v178 = 1.0;
        v18 = flt_4C7F8[LOBYTE(a4)];
      }
      v164 = v18;
      v201 = 0.0;
      v175 = 0.0;
      v197 = v178 + v6;
      v117 = v164 + v6;
      sub_27FDC(v117, v197);
      v182 = v6;
      v19 = v161 - v164;
      v118 = v19;
      sub_27FDC(v118, v197);
      v209 = v19;
      v152 = v197;
      v8 = v178;
LABEL_29:
      v20 = v8 - v161;
      v119 = v20;
      sub_27FDC(v119, v152);
      v172 = v20;
LABEL_21:
      v12 = v201;
      goto LABEL_22;
    case 4:
      v198 = v6 * v6;
      v188 = flt_4C7F8[LOBYTE(a4)];
      v153 = (float)LOBYTE(a5);
      v21 = v6 * 10.0;
      v120 = v21;
      sub_27FDC(v120, v153);
      v179 = v21;
      v202 = v198 + v179 + 1.0;
      v22 = v198 * v188;
      v121 = v22;
      sub_27FDC(v121, v202);
      v175 = v22;
      v182 = v22;
      v23 = v22 + v22;
      goto LABEL_31;
    case 5:
      v198 = v6 * v6;
      v189 = flt_4C7F8[LOBYTE(a4)];
      v154 = (float)LOBYTE(a5);
      v25 = v6 * 10.0;
      v123 = v25;
      sub_27FDC(v123, v154);
      v179 = v25;
      v202 = v198 + v179 + 1.0;
      sub_27FDC(v189, v202);
      v175 = v189;
      v182 = v189;
      v23 = -(v189 + v189);
      goto LABEL_31;
    case 6:
      v198 = v6 * v6;
      if ( LOBYTE(a4) >= 0x40u )
      {
        v26 = v6 * flt_4C860[LOBYTE(a4)];
        v180 = v26;
        v165 = v26 * v26;
        v27 = v6 + v6;
        v159 = v27;
        v203 = v27 + v198 + 1.0;
        v28 = v180 + v180 + v165 + 1.0;
        v124 = v28;
        sub_27FDC(v124, v203);
        v182 = v28;
        v29 = v165 + v165 - 2.0;
        v125 = v29;
        sub_27FDC(v125, v203);
        v209 = v29;
        v30 = 1.0 - v180 - v180 + v165;
        v126 = v30;
        sub_27FDC(v126, v203);
        goto LABEL_36;
      }
      v33 = v6 * *((float *)&unk_4CA60 - LOBYTE(a4));
      v166 = v33 * v33;
      v34 = v33 + v33;
      v190 = v34;
      v204 = v34 + v166 + 1.0;
      v35 = v6 + v6 + v198 + 1.0;
      v128 = v35;
      sub_27FDC(v128, v204);
      v182 = v35;
      v36 = v198 + v198 - 2.0;
      v129 = v36;
      sub_27FDC(v129, v204);
      v209 = v36;
      v37 = 1.0 - v161 - v161 + v198;
      v130 = v37;
      sub_27FDC(v130, v204);
      v175 = v37;
      v38 = 2.0 - v166 - v166;
      v131 = v38;
      sub_27FDC(v131, v204);
      v172 = v38;
      v155 = v204;
      v12 = v190 - 1.0 - v166;
      break;
    case 7:
      v198 = v6 * v6;
      if ( LOBYTE(a4) < 0x40u )
      {
        v42 = 4 * LOBYTE(a4);
        v192 = *(float *)((char *)&unk_4C9F8 - v42);
        v168 = *(float *)((char *)&unk_4CA60 - v42);
        v205 = (v168 + v6) * (v168 + v6);
        v43 = v6 + v6 + v198 + 1.0;
        v135 = v43;
        sub_27FDC(v135, v205);
        v182 = v43;
        v44 = v198 + v198 - 2.0;
        v136 = v44;
        sub_27FDC(v136, v205);
        v209 = v44;
        v45 = 1.0 - v161 - v161 + v198;
        v137 = v45;
        sub_27FDC(v137, v205);
        v175 = v45;
        v46 = v192 + v192 - v198 - v198;
        v138 = v46;
        sub_27FDC(v138, v205);
        v172 = v46;
        v155 = v205;
        v12 = (v161 - v168) * (v168 - v161);
      }
      else
      {
        v39 = 4 * LOBYTE(a4) - 208;
        v167 = *(float *)((char *)&dword_4C930 + v39);
        v159 = v6 + v6;
        v191 = *(float *)((char *)&dword_4C8C8 + v39);
        v203 = v6 + v6 + v198 + 1.0;
        v40 = v6 + v167;
        v132 = v40 * v40;
        sub_27FDC(v132, v203);
        v182 = v40;
        v41 = v198 + v198 - v191 - v191;
        v133 = v41;
        sub_27FDC(v133, v203);
        v209 = v41;
        v30 = v167 - v161;
        v134 = v30 * v30;
        sub_27FDC(v134, v203);
LABEL_36:
        v175 = v30;
        v31 = 2.0 - v198 - v198;
        v127 = v31;
        sub_27FDC(v127, v203);
        v172 = v31;
        v155 = v203;
        v32 = v159;
LABEL_46:
        v12 = v32 - 1.0 - v198;
      }
      break;
    case 8:
      v198 = v6 * v6;
      v156 = (float)LOBYTE(a5);
      v47 = v6 * 10.0;
      v139 = v47;
      sub_27FDC(v139, v156);
      v179 = v47;
      v202 = v198 + v47 + 1.0;
      v140 = v47;
      sub_27FDC(v140, v202);
      v182 = v47;
      v175 = -v47;
      v23 = 0.0;
LABEL_31:
      v209 = v23;
      v24 = 2.0 - v198 - v198;
      v122 = v24;
      sub_27FDC(v122, v202);
      goto LABEL_32;
    case 9:
      v198 = v6 * v6;
      v157 = (float)LOBYTE(a5);
      v48 = v6 * 10.0;
      v141 = v48;
      sub_27FDC(v141, v157);
      v179 = v48;
      v202 = v198 + v179 + 1.0;
      v49 = v198 + 1.0;
      v142 = v49;
      sub_27FDC(v142, v202);
      v175 = v49;
      v182 = v49;
      v50 = v198 + v198 - 2.0;
      v143 = v50;
      sub_27FDC(v143, v202);
      v209 = v50;
      v24 = -v50;
LABEL_32:
      v172 = v24;
      goto LABEL_45;
    case 0xA:
      v198 = v6 * v6;
      v158 = (float)LOBYTE(a5);
      v51 = v6 * 10.0;
      v144 = v51;
      sub_27FDC(v144, v158);
      v179 = v51;
      if ( LOBYTE(a4) < 0x40u )
      {
        v170 = v51 * *((float *)&unk_4C9F8 - LOBYTE(a4));
        v206 = v198 + v170 + 1.0;
        v149 = v198 + v51 + 1.0;
        sub_27FDC(v149, v206);
        v182 = v51;
        v55 = v198 + v198 - 2.0;
        v150 = v55;
        sub_27FDC(v150, v206);
        v209 = v55;
        v172 = -v55;
        v56 = 1.0 - v179 + v198;
        v151 = v56;
        sub_27FDC(v151, v206);
        v175 = v56;
        v155 = v206;
        v32 = v170;
      }
      else
      {
        v169 = v51 * flt_4C7F8[LOBYTE(a4)];
        v202 = v198 + v51 + 1.0;
        v52 = v198 + v169 + 1.0;
        v145 = v52;
        sub_27FDC(v145, v202);
        v182 = v52;
        v53 = v198 + v198 - 2.0;
        v146 = v53;
        sub_27FDC(v146, v202);
        v209 = v53;
        v172 = -v53;
        v54 = 1.0 - v169 + v198;
        v147 = v54;
        sub_27FDC(v147, v202);
        v175 = v54;
LABEL_45:
        v155 = v202;
        v32 = v179;
      }
      goto LABEL_46;
    case 0xB:
      v12 = 0.0;
      v172 = 0.0;
      v175 = 0.0;
      v209 = 0.0;
      v57 = flt_4C7F8[LOBYTE(a4)];
      goto LABEL_51;
    default:
      v12 = 0.0;
      v172 = 0.0;
      v175 = 0.0;
      v209 = 0.0;
      v57 = 0.0;
LABEL_51:
      v182 = v57;
      goto LABEL_22;
  }
  v148 = v12;
  sub_27FDC(v148, v155);
LABEL_22:
  if ( LOBYTE(a1) != 1 )
  {
    v186 = v182 * 128.0;
    v78 = v186;
    if ( v76 != v77 )
      v79 = v78 - 0.5;
    else
      v79 = v78 + 0.5;
    v208 = v79;
    v81 = v209 * 128.0;
    v211 = v81;
    if ( v82 != v83 )
      v84 = v81 - 0.5;
    else
      v84 = v81 + 0.5;
    v200 = v84;
    v86 = v175 * 128.0;
    v160 = v86;
    if ( v87 != v88 )
      v89 = v86 - 0.5;
    else
      v89 = v86 + 0.5;
    v162 = v89;
    v91 = v172 * 128.0;
    v173 = v91;
    if ( v92 != v93 )
      v94 = v91 - 0.5;
    else
      v94 = v91 + 0.5;
    v194 = v94;
    v181 = v12 * 128.0;
    v98 = v181;
    if ( v96 != v97 )
      v99 = v98 - 0.5;
    else
      v99 = v98 + 0.5;
    v171 = v99;
    v184 = (double)(__int16)sub_27FAD(v208) - v186;
    v212 = (double)(__int16)sub_27FAD(v200) - v211;
    v176 = (double)(__int16)sub_27FAD(v162) - v160;
    v174 = (double)(__int16)sub_27FAD(v194) - v173;
    v100 = (double)(__int16)sub_27FAD(v171) - v181;
    v101 = v184;
    v102 = v212 + v184 + v176;
    if ( v102 < -0.5 )
    {
      if ( v212 <= (double)v176 )
      {
        if ( v101 <= v212 )
        {
LABEL_88:
          v103 = v208 + 1.0;
LABEL_97:
          v208 = v103;
          goto LABEL_102;
        }
        v104 = v200 + 1.0;
LABEL_90:
        v200 = v104;
        goto LABEL_102;
      }
      if ( v101 <= v176 )
        goto LABEL_88;
      v105 = v162 + 1.0;
LABEL_101:
      v162 = v105;
LABEL_102:
      v106 = v174;
      v107 = v174 + v100;
      if ( v107 >= -0.5 )
      {
        if ( v107 <= 0.5 )
          goto LABEL_112;
        if ( v106 > v100 )
        {
          v108 = v194 - 1.0;
          goto LABEL_105;
        }
        v109 = v171 - 1.0;
      }
      else
      {
        if ( v106 <= v100 )
        {
          v108 = v194 + 1.0;
LABEL_105:
          v194 = v108;
LABEL_112:
          word_CB910[*a6] = sub_27FAD(v208) & 0x3FF;
          word_CB910[a6[1]] = sub_27FAD(v200) & 0x3FF;
          word_CB910[a6[2]] = sub_27FAD(v162) & 0x3FF;
          word_CB910[a6[3]] = sub_27FAD(v194) & 0x3FF;
          v73 = sub_27FAD(v171);
          v74 = a6[4];
          v112 = a6;
          v111 = 5;
          goto LABEL_113;
        }
        v109 = v171 + 1.0;
      }
      v171 = v109;
      goto LABEL_112;
    }
    if ( v102 <= 0.5 )
      goto LABEL_102;
    if ( v212 <= (double)v176 )
    {
      if ( v101 <= v176 )
      {
        v105 = v162 - 1.0;
        goto LABEL_101;
      }
    }
    else if ( v101 <= v212 )
    {
      v104 = v200 - 1.0;
      goto LABEL_90;
    }
    v103 = v208 - 1.0;
    goto LABEL_97;
  }
  v14 = v182 * 128.0;
  v185 = v14;
  if ( v15 != v16 )
    v17 = v14 - 0.5;
  else
    v17 = v14 + 0.5;
  v207 = v17;
  v210 = v209 * 128.0;
  v61 = v210;
  if ( v59 != v60 )
    v62 = v61 - 0.5;
  else
    v62 = v61 + 0.5;
  v199 = v62;
  v64 = v172 * 512.0;
  if ( v65 != v66 )
    v67 = v64 - 0.5;
  else
    v67 = v64 + 0.5;
  v193 = v67;
  v183 = (double)(__int16)sub_27FAD(v207) - v185;
  v68 = (double)(__int16)sub_27FAD(v199) - v210;
  v69 = v183;
  v70 = v68 + v183;
  if ( v70 >= -0.5 )
  {
    if ( v70 <= 0.5 )
      goto LABEL_69;
    if ( v69 > v68 )
    {
      v71 = v207 - 1.0;
      goto LABEL_62;
    }
    v72 = v199 - 1.0;
LABEL_68:
    v199 = v72;
    goto LABEL_69;
  }
  if ( v69 > v68 )
  {
    v72 = v199 + 1.0;
    goto LABEL_68;
  }
  v71 = v207 + 1.0;
LABEL_62:
  v207 = v71;
LABEL_69:
  word_CB910[*a6] = sub_27FAD(v207) & 0x3FF;
  word_CB910[a6[1]] = sub_27FAD(v199) & 0x3FF;
  v73 = sub_27FAD(v193);
  v74 = a6[2];
  v112 = a6;
  v111 = 3;
LABEL_113:
  word_CB910[v74] = v73 & 0x3FF;
  return sub_1F243(v111, v112);
}

