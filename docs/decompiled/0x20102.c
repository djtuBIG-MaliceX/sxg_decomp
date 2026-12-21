// sub_20102 @ 0x20102 size 0x162
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_20102(float a1, float a2, unsigned __int8 a3, unsigned __int8 *a4)
{
  double v4; // st7
  double v5; // st6
  double v6; // st7
  double v7; // st6
  double v8; // st7
  double v10; // st7
  char v11; // c0
  char v12; // c2
  double v13; // st7
  double v15; // st6
  char v16; // c0
  char v17; // c2
  double v18; // st6
  float v20; // [esp+0h] [ebp-Ch]
  float v21; // [esp+0h] [ebp-Ch]
  float v22; // [esp+4h] [ebp-8h]
  float v23; // [esp+14h] [ebp+8h]
  float v24; // [esp+18h] [ebp+Ch]
  float v25; // [esp+18h] [ebp+Ch]
  float v26; // [esp+18h] [ebp+Ch]
  float v27; // [esp+18h] [ebp+Ch]

  if ( LOBYTE(a1) == 0 )
  {
    v23 = flt_4C7F8[a3];
    v8 = (double)LOBYTE(a2) + 8.0;
    v21 = v8;
    sub_27FDC(v21, 18.0);
    v26 = v8;
    v4 = v8 * v23;
    v7 = 1.0 - v26;
    goto LABEL_8;
  }
  if ( LOBYTE(a1) == 1 )
  {
    v23 = flt_4C7F8[a3];
    v6 = (double)LOBYTE(a2) + 8.0;
    v20 = v6;
    sub_27FDC(v20, 18.0);
    v25 = v6;
    v4 = v6 * v23;
    v7 = v25 - 1.0;
LABEL_8:
    v5 = v7 * v23;
    goto LABEL_9;
  }
  if ( LOBYTE(a1) != 2 )
  {
    v24 = 0.0;
    v4 = 0.0;
    goto LABEL_10;
  }
  v4 = flt_4C7F8[a3];
  v5 = 0.0;
LABEL_9:
  v24 = v5;
LABEL_10:
  if ( byte_CBB90 != 0 )
  {
    v4 = flt_4C7F8[a3];
    v24 = 0.0;
  }
  v10 = v4 * 512.0;
  if ( v11 != v12 )
    v13 = v10 - 0.5;
  else
    v13 = v10 + 0.5;
  v15 = v24 * 512.0;
  if ( v16 != v17 )
    v18 = v15 - 0.5;
  else
    v18 = v15 + 0.5;
  v27 = v18;
  v22 = v13;
  word_CB910[*a4] = sub_27FAD(v22) & 0x3FF;
  word_CB910[a4[1]] = sub_27FAD(v27) & 0x3FF;
  return sub_1F243(2u, a4);
}

