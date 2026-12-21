// sub_251F5 @ 0x251f5 size 0x17f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_251F5(int a1, int a2)
{
  int v2; // ecx
  float *v3; // edx
  __int16 v4; // fps
  double v5; // st7
  bool v6; // c0
  bool v7; // c2
  bool v8; // c3
  int v9; // ecx
  float *v10; // edx
  __int16 v11; // fps
  double v12; // st7
  bool v13; // c0
  bool v14; // c2
  bool v15; // c3
  double v16; // st7
  int v17; // eax
  float *v18; // edx
  float *v19; // ecx
  double v20; // st6
  double v21; // st5
  float *v22; // ecx
  double v23; // st7
  int v24; // eax
  float *v25; // edx
  double v26; // st6
  double v27; // st5
  double v28; // st3
  double v29; // st4

  if ( a2 != 0 && (dword_CBBA4 & 2) == 0 )
  {
    if ( dword_CE88C != 0 )
    {
      v9 = 2 * a2;
      v10 = (float *)(a1 + 0x4000);
      while ( v9 != 0 )
      {
        v12 = fabs(*v10);
        v14 = isnan(v12);
        v13 = v12 < 1.0;
        v15 = v12 == 1.0;
        ++v10;
        --v9;
        if ( (v11 & 0x100) == 0 )
        {
          dword_CE88C = 0;
          goto LABEL_4;
        }
      }
    }
    else
    {
LABEL_4:
      off_5731C[0](a1, a2);
      v2 = 2 * a2;
      v3 = (float *)(a1 + 0x4000);
      while ( v2 != 0 )
      {
        v5 = fabs(*v3);
        v7 = isnan(v5);
        v6 = v5 < 1.0;
        v8 = v5 == 1.0;
        ++v3;
        --v2;
        if ( (v4 & 0x100) == 0 )
          goto LABEL_13;
      }
      dword_CE88C = 1;
LABEL_13:
      if ( (dword_CBBA4 & 0x80) == 0 )
      {
        v16 = flt_CBC00;
        v17 = a2 >> 1;
        v18 = (float *)(a1 + 0x4000);
        v19 = (float *)(a1 + 0x2000);
        v20 = flt_CBC04;
        do
        {
          v21 = v18[1] * v20 + *v18 * v16 + *v19;
          v19[2] = v18[3] * v20 + v18[2] * v16 + v19[2];
          *v19 = v21;
          v18 += 4;
          --v17;
          v19 += 4;
        }
        while ( v17 != 0 );
      }
      if ( (dword_CBBA4 & 0x20) == 0 )
      {
        v22 = (float *)a1;
        v23 = flt_CBC14;
        v24 = a2 >> 1;
        v25 = (float *)(a1 + 0x4000);
        v26 = flt_CBBF0;
        do
        {
          v27 = v25[1] * v26 + v22[1];
          v28 = *v25 * v23 + *v22;
          v29 = v25[3] * v26 + v22[3];
          v22[2] = v25[2] * v23 + v22[2];
          *v22 = v28;
          v22[3] = v29;
          v22[1] = v27;
          v25 += 4;
          --v24;
          v22 += 4;
        }
        while ( v24 != 0 );
      }
    }
  }
}

