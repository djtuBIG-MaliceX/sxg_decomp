// sub_24798 @ 0x24798 size 0x202
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_24798(int a1, int a2)
{
  int v2; // ecx
  float *v3; // ebx
  int v4; // edi
  double v5; // st7
  int v6; // eax
  int v7; // eax
  double v8; // st5
  double v9; // st7
  double v10; // st5
  double v11; // st7
  double v12; // st5
  double v13; // st6
  double v14; // st4
  double v15; // st7
  double v16; // st5
  double v17; // st7
  double v18; // st7
  __int16 v19; // fps
  bool v20; // c0
  bool v21; // c2
  bool v22; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = (float *)(a1 + 24576);
    LOWORD(v4) = dword_CE880;
    do
    {
      v5 = *v3 * flt_CBD6C + v3[1] * flt_CBD70;
      v6 = dword_CC04C;
      dword_CC04C = *(_DWORD *)v3;
      *(_DWORD *)v3 = v6;
      v7 = dword_CC050;
      dword_CC050 = *((_DWORD *)v3 + 1);
      *((_DWORD *)v3 + 1) = v7;
      v8 = flt_CBD74 * flt_CC010;
      flt_CC010 = v5;
      v9 = flt_CBD7C * flt_CC014 + flt_CBD78 * v5 + v8;
      v10 = flt_CBD80 * flt_CC014;
      flt_CC014 = v9;
      v11 = flt_CBD88 * flt_CC018 + flt_CBD84 * v9 + v10;
      flt_CC018 = v11;
      v12 = flt_CBE40 * flt_CC01C;
      flt_CC01C = v11;
      v13 = flt_CC020;
      v14 = flt_CBE48 * flt_CC020 + flt_CBE44 * v11 + v12;
      v15 = flt_CBE5C * v14
          + flt_CBE58 * flt_CC020
          + flt_CBE50 * flt_CC028
          + flt_CBE54 * flt_CC024
          + flt_CBE4C * flt_CC02C;
      flt_CC020 = v14;
      flt_CC02C = flt_CC028;
      flt_CC024 = v13;
      v16 = flt_CBE60 * flt_CC028;
      flt_CC028 = v15;
      v17 = flt_CBE68 * flt_CC030 + flt_CBE64 * v15 + v16;
      *(float *)&dword_CC050 = (flt_CBE84 * v17 + flt_CBE7C * *(float *)&dword_CC050) * flt_CC058;
      *(float *)&dword_CC04C = (flt_CBE78 * v17 + flt_CBE6C * *(float *)&dword_CC04C) * flt_CC058;
      flt_CC030 = v17;
      v18 = flt_CC058 * flt_CBEAC + flt_CBEA8;
      flt_CC058 = v18;
      v21 = isnan(v18);
      v20 = v18 < 1.0;
      v22 = v18 == 1.0;
      if ( (v19 & 0x100) == 0 )
        flt_CC058 = 1.0;
      --v2;
      v3 += 2;
      v4 = ((_WORD)v4 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CE880 = v4;
  }
}

