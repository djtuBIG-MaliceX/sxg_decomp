// sub_25374 @ 0x25374 size 0x1f1
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_25374(int a1, int a2)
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
  double v22; // st3
  double v23; // st4
  double v24; // st7
  int v25; // eax
  float *v26; // edx
  float *v27; // ecx
  double v28; // st6
  double v29; // st5
  float *v30; // ecx
  double v31; // st7
  int v32; // eax
  float *v33; // edx
  double v34; // st6
  double v35; // st5
  double v36; // st3
  double v37; // st4

  if ( a2 != 0 && (dword_CBBA4 & 4) == 0 )
  {
    if ( dword_CE890 != 0 )
    {
      v9 = 2 * a2;
      v10 = (float *)(a1 + 24576);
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
          dword_CE890 = 0;
          goto LABEL_4;
        }
      }
    }
    else
    {
LABEL_4:
      off_57320(a1, a2);
      v2 = 2 * a2;
      v3 = (float *)(a1 + 24576);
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
      dword_CE890 = 1;
LABEL_13:
      if ( (dword_CBBA4 & 0x200) == 0 )
      {
        v16 = flt_CBBC4;
        v17 = a2 >> 1;
        v18 = (float *)(a1 + 24576);
        v19 = (float *)(a1 + 0x4000);
        v20 = flt_CBBD0;
        do
        {
          v21 = v18[1] * v20 + v19[1];
          v22 = *v18 * v16 + *v19;
          v23 = v18[3] * v20 + v19[3];
          v19[2] = v18[2] * v16 + v19[2];
          *v19 = v22;
          v19[3] = v23;
          v19[1] = v21;
          v18 += 4;
          --v17;
          v19 += 4;
        }
        while ( v17 != 0 );
      }
      if ( (dword_CBBA4 & 0x100) == 0 )
      {
        v24 = flt_CBC08;
        v25 = a2 >> 1;
        v26 = (float *)(a1 + 24576);
        v27 = (float *)(a1 + 0x2000);
        v28 = flt_CBC0C;
        do
        {
          v29 = v26[1] * v28 + *v26 * v24 + *v27;
          v27[2] = v26[3] * v28 + v26[2] * v24 + v27[2];
          *v27 = v29;
          v26 += 4;
          --v25;
          v27 += 4;
        }
        while ( v25 != 0 );
      }
      if ( (dword_CBBA4 & 0x40) == 0 )
      {
        v30 = (float *)a1;
        v31 = flt_CBC18;
        v32 = a2 >> 1;
        v33 = (float *)(a1 + 24576);
        v34 = flt_CBBF4;
        do
        {
          v35 = v33[1] * v34 + v30[1];
          v36 = *v33 * v31 + *v30;
          v37 = v33[3] * v34 + v30[3];
          v30[2] = v33[2] * v31 + v30[2];
          *v30 = v36;
          v30[3] = v37;
          v30[1] = v35;
          v33 += 4;
          --v32;
          v30 += 4;
        }
        while ( v32 != 0 );
      }
    }
  }
}

