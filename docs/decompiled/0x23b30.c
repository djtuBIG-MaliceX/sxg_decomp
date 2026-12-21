// sub_23B30 @ 0x23b30 size 0x460
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_23B30(float *a1, int a2)
{
  int i; // edi
  double v4; // st7
  double v5; // st6
  double v6; // st7
  double v7; // st6
  double v8; // st7
  unsigned __int8 v10; // c0
  unsigned __int8 v11; // c3
  double v12; // st7
  double v13; // st6
  double v14; // st5
  double v15; // st5
  double v16; // st7
  double v17; // st7
  double v18; // st6
  double v19; // st5
  double v20; // st5
  double v21; // st7
  float v22; // [esp+10h] [ebp-8h]
  float v23; // [esp+14h] [ebp-4h]
  float v24; // [esp+24h] [ebp+Ch]
  float v25; // [esp+24h] [ebp+Ch]
  float v26; // [esp+24h] [ebp+Ch]
  float v27; // [esp+24h] [ebp+Ch]
  float v28; // [esp+24h] [ebp+Ch]
  float v29; // [esp+24h] [ebp+Ch]

  for ( i = a2; i != 0; --i )
  {
    v4 = *a1;
    *(_DWORD *)a1 = dword_CC04C;
    v5 = flt_CBD74 * flt_CC010 + flt_CBD6C * flt_CC00C + flt_CBD70 * v4;
    flt_CC00C = v4;
    flt_CC014 = flt_CBD80 * flt_CC014 + flt_CBD78 * flt_CC010 + flt_CBD7C * v5;
    flt_CC010 = v5;
    v6 = a1[1];
    *((_DWORD *)a1 + 1) = dword_CC050;
    v7 = flt_CBD8C * flt_CC004 + flt_CBD84 * flt_CC000 + flt_CBD88 * v6;
    flt_CC000 = v6;
    flt_CC008 = flt_CBD98 * flt_CC008 + flt_CBD90 * flt_CC004 + flt_CBD94 * v7;
    flt_CC004 = v7;
    v22 = flt_CBDAC * flt_CC02C + flt_CBDA8 * flt_CC028 + flt_CBDA4 * flt_CC024;
    v23 = flt_CBDB8 * flt_CC044 + flt_CBDB4 * flt_CC040 + flt_CBDB0 * flt_CC03C;
    *(float *)&dword_CC04C = (flt_CBE48 * flt_CC038 + flt_CBE4C * flt_CC040 + flt_CBE40 * flt_CC014 + flt_CBE44 * v22)
                           * flt_CC058;
    *(float *)&dword_CC050 = (flt_CBE50 * flt_CC008 + flt_CBE54 * v23) * flt_CC058;
    v8 = flt_CBD9C + flt_CC048;
    flt_CC048 = v8;
    if ( (v10 | v11) == 0 )
    {
      flt_CC048 = v8 - 2.0;
      v8 = v8 - 2.0;
    }
    sub_250CC(v8);
    v24 = v8 * flt_CBDC4 + flt_CBDC0;
    v12 = 1.0 - (double)(1 << (int)v24) * 0.00390625 * (v24 - (double)(int)v24 + 1.0);
    v13 = flt_CBDCC * flt_CC008 + flt_CBDC8 * flt_CC014 + flt_CBDD4 * v23 + flt_CBDD0 * v22;
    v14 = flt_CC01C * v12 + flt_CC018 - v12 * v13;
    flt_CC018 = v13;
    v25 = flt_CC020 * v12 + flt_CC01C - v14 * v12;
    flt_CC01C = v14;
    v15 = flt_CC024 * v12 + flt_CC020 - v12 * v25;
    flt_CC020 = v25;
    v26 = flt_CC028 * v12 + flt_CC024 - v15 * v12;
    flt_CC024 = v15;
    flt_CC02C = flt_CC02C * v12 + flt_CC028 - v12 * v26;
    flt_CC028 = v26;
    v16 = flt_CC048 - flt_CBE28;
    sub_250CC(v16);
    if ( v16 > 1.0 )
      v16 = 2.0 - v16;
    v27 = flt_CBE30 * v16 + flt_CBE2C;
    v17 = 1.0 - (double)(1 << (int)v27) * 0.00390625 * (v27 - (double)(int)v27 + 1.0);
    v18 = flt_CBE34 * flt_CC008 + flt_CBE3C * v23 + flt_CBE38 * v22;
    v19 = flt_CC034 * v17 + flt_CC030 - v17 * v18;
    flt_CC030 = v18;
    v28 = flt_CC038 * v17 + flt_CC034 - v19 * v17;
    flt_CC034 = v19;
    v20 = flt_CC03C * v17 + flt_CC038 - v17 * v28;
    flt_CC038 = v28;
    v29 = flt_CC040 * v17 + flt_CC03C - v20 * v17;
    flt_CC03C = v20;
    flt_CC044 = flt_CC044 * v17 + flt_CC040 - v17 * v29;
    flt_CC040 = v29;
    v21 = flt_CBEAC * flt_CC058 + flt_CBEA8;
    if ( v21 <= 1.0 )
      flt_CC058 = v21;
    else
      flt_CC058 = 1.0;
    a1 += 2;
  }
}

