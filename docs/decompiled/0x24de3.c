// sub_24DE3 @ 0x24de3 size 0x2d2
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_24DE3(float *a1, float a2)
{
  float v3; // edi
  double v4; // st7
  double v5; // st6
  double v6; // st5
  double v7; // st6
  double v8; // st5
  double v9; // st7
  unsigned __int8 v11; // c0
  unsigned __int8 v12; // c3
  double v13; // st5
  double v14; // st5
  double v15; // st6
  float v16; // [esp+1Ch] [ebp+Ch]

  v3 = a2;
  if ( a2 != 0.0 )
  {
    v4 = a2;
    do
    {
      v5 = *a1;
      *(_DWORD *)a1 = dword_CC04C;
      --LODWORD(v3);
      v6 = flt_CBDC0 * flt_CC010 + flt_CBDB8 * flt_CC00C + flt_CBDBC * v5;
      flt_CC00C = v5;
      flt_CC014 = flt_CBDCC * flt_CC014 + flt_CBDC4 * flt_CC010 + flt_CBDC8 * v6;
      flt_CC010 = v6;
      v7 = a1[1];
      *((_DWORD *)a1 + 1) = dword_CC050;
      v8 = flt_CBD7C * flt_CC020 + flt_CBD74 * flt_CC01C + flt_CBD78 * v7;
      flt_CC024 = flt_CBD88 * flt_CC024 + flt_CBD80 * flt_CC020 + flt_CBD84 * v8;
      flt_CC020 = v8;
      flt_CC01C = v7;
      if ( (LOBYTE(v3) & 3) == 3 )
      {
        v9 = flt_CBDB0 + flt_CC048;
        flt_CC048 = v9;
        if ( (v11 | v12) == 0 )
        {
          flt_CC048 = v9 - 2.0;
          v9 = v9 - 2.0;
        }
        sub_250CC(v9);
        v16 = v9 * flt_CBDD0 - flt_CBDD4;
        v4 = (v16 - (double)(int)v16 + 1.0) * ((double)(1 << (int)v16) * flt_CBEB4);
        if ( v4 >= 1.0 )
          v4 = 1.0;
        if ( v4 <= -1.0 )
          v4 = -1.0;
      }
      v13 = (flt_CBDE0 * flt_CC02C + flt_CBDDC * flt_CC028 + flt_CBDD8 * flt_CC014) * v4 + flt_CBDE4 * flt_CC028;
      flt_CC028 = v13;
      flt_CC02C = flt_CBDEC * flt_CC02C + v13 * v4;
      *(float *)&dword_CC04C = (flt_CBEA0 * v13 + flt_CBE9C * flt_CC014) * flt_CC058;
      v14 = (flt_CBE14 * flt_CC034 + flt_CBE10 * flt_CC030 + flt_CBE0C * flt_CC024 + flt_CBE08 * flt_CC014) * v4
          + flt_CBE18 * flt_CC030;
      flt_CC030 = v14;
      flt_CC034 = flt_CBE20 * flt_CC034 + v14 * v4;
      *(float *)&dword_CC050 = (flt_CBE6C * v14 + flt_CBE64 * flt_CC024) * flt_CC058;
      v15 = flt_CBEAC * flt_CC058 + flt_CBEA8;
      if ( v15 <= 1.0 )
        flt_CC058 = v15;
      else
        flt_CC058 = 1.0;
      a1 += 2;
    }
    while ( v3 != 0.0 );
  }
}

