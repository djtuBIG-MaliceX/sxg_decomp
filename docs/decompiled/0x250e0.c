// sub_250E0 @ 0x250e0 size 0x115
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_250E0(int a1, int a2)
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
  float *v16; // ecx
  int v17; // eax
  float *v18; // edx
  double v19; // st5
  double v20; // st3
  double v21; // st4

  if ( a2 != 0 && (dword_CBBA4 & 1) == 0 )
  {
    if ( dword_CE888 != 0 )
    {
      v9 = 2 * a2;
      v10 = (float *)(a1 + 0x2000);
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
          dword_CE888 = 0;
          goto LABEL_4;
        }
      }
    }
    else
    {
LABEL_4:
      off_57318[0](a1, a2);
      v2 = 2 * a2;
      v3 = (float *)(a1 + 0x2000);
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
      dword_CE888 = 1;
LABEL_13:
      if ( (dword_CBBA4 & 0x10) == 0 )
      {
        v16 = (float *)a1;
        v17 = a2 >> 1;
        v18 = (float *)(a1 + 0x2000);
        do
        {
          v19 = v18[1] * 1.0 + v16[1];
          v20 = *v18 * 1.0 + *v16;
          v21 = v18[3] * 1.0 + v16[3];
          v16[2] = v18[2] * 1.0 + v16[2];
          *v16 = v20;
          v16[3] = v21;
          v16[1] = v19;
          v18 += 4;
          --v17;
          v16 += 4;
        }
        while ( v17 != 0 );
      }
    }
  }
}

