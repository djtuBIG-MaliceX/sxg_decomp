// sub_216F4 @ 0x216f4 size 0x3fe
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
void __stdcall sub_216F4(int a1, int a2)
{
  int v2; // ecx
  int v3; // ebx
  int v4; // esi
  int v5; // edi
  double v6; // st7
  int v7; // edx
  double v8; // st5
  double v9; // st7
  double v10; // st5
  double v11; // st7
  double v12; // st5
  double v13; // st7
  int v14; // eax
  int v15; // edx
  double v16; // st6
  double v17; // st5
  double v18; // st6
  double v19; // rtt
  int v20; // edx
  double v21; // st5
  double v22; // st4
  double v23; // st7
  double v24; // st4
  double v25; // st3
  int v26; // edx
  double v27; // st5
  double v28; // st4
  double v29; // st7
  double v30; // st5
  double v31; // st4
  int v32; // edx
  int v33; // eax
  double v34; // st7
  double v35; // st6
  int v36; // eax
  double v37; // st3
  double v38; // st7
  int v39; // eax
  double v40; // st4
  double v41; // st7
  __int16 v42; // fps
  bool v43; // c0
  bool v44; // c2
  bool v45; // c3

  v2 = a2;
  if ( a2 != 0 )
  {
    v3 = a1 + 0x2000;
    v4 = dword_CBB98;
    LOWORD(v5) = dword_CC848;
    do
    {
      v6 = *(float *)v3;
      v7 = dword_CBFC8;
      *(_DWORD *)v3 = dword_CBFC4;
      *(_DWORD *)(v3 + 4) = v7;
      v8 = flt_CBC6C * flt_CBFB8;
      flt_CBFB8 = v6;
      v9 = flt_CBC74 * flt_CBFBC + flt_CBC70 * v6 + v8;
      v10 = flt_CBC78 * flt_CBFBC;
      flt_CBFBC = v9;
      v11 = flt_CBC80 * flt_CBFC0 + flt_CBC7C * v9 + v10;
      flt_CBFC0 = v11;
      v12 = v11;
      v13 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBED8) & 0x7FFF));
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEFC) & 0x7FFF)) = v13 * flt_CBC84 + v12;
      v14 = ((_WORD)v5 + (_WORD)dword_CBEE4) & 0x7FFF;
      v15 = ((_WORD)v5 + (_WORD)dword_CBEEC) & 0x7FFF;
      v16 = flt_CBC68 * v13 + flt_CBC64 * *(float *)(v4 + 4 * v14);
      v17 = flt_CBCA4 * v16;
      v18 = v16 * flt_CBC9C + flt_CBC98 * *(float *)(v4 + 4 * v15);
      v19 = v17 + flt_CBCA0 * *(float *)(v4 + 4 * v15);
      v20 = ((_WORD)v5 + (_WORD)dword_CBF0C) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEF8) & 0x7FFF)) = v13 * flt_CBC60
                                                                       + flt_CBC5C * *(float *)(v4 + 4 * v14);
      *(float *)(v4 + 4 * v20) = v18;
      v21 = flt_CBFCC * flt_CBD1C;
      v22 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEE8) & 0x7FFF));
      flt_CBFCC = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEE8) & 0x7FFF));
      v23 = flt_CBD24 * v19 + v21 + v22 * flt_CBD20;
      v24 = flt_CBFD0 * flt_CBD28;
      v25 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF28) & 0x7FFF));
      flt_CBFD0 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF28) & 0x7FFF));
      v26 = ((_WORD)v5 + (_WORD)dword_CBF3C) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF34) & 0x7FFF)) = flt_CBD30 * v19 + v24 + v25 * flt_CBD2C;
      *(float *)(v4 + 4 * v26) = v23;
      v27 = flt_CBFD4 * flt_CBD40;
      v28 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF30) & 0x7FFF));
      flt_CBFD4 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF30) & 0x7FFF));
      v29 = flt_CBD48 * v19 + v27 + v28 * flt_CBD44;
      v30 = flt_CBFD8 * flt_CBD4C;
      v31 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF38) & 0x7FFF));
      flt_CBFD8 = *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF38) & 0x7FFF));
      v32 = ((_WORD)v5 + (_WORD)dword_CBF44) & 0x7FFF;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF40) & 0x7FFF)) = v19 * flt_CBD54 + v30 + v31 * flt_CBD50;
      *(float *)(v4 + 4 * v32) = v29;
      v33 = ((_WORD)v5 + (_WORD)dword_CBFB4) & 0x7FFF;
      v34 = flt_CBC38 * *(float *)(v4 + 4 * v33);
      v35 = flt_CBC24 * *(float *)(v4 + 4 * v33)
          + (*(float *)(v4 + 4 * (((_WORD)v5 + LOWORD(dword_CBEB8[0])) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEBC) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEC0) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEC4) & 0x7FFF)))
          * flt_CBC28;
      v36 = ((_WORD)v5 + (_WORD)dword_CBF00) & 0x7FFF;
      v37 = flt_CBCCC * *(float *)(v4 + 4 * v36);
      *(float *)&dword_CBFC4 = (flt_CBCD8 * v35 + flt_CBCD4 * *(float *)(v4 + 4 * v36)) * flt_CC064;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF18) & 0x7FFF)) = v35 * flt_CBCD0 + v37;
      v38 = v34
          + (*(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBEC8) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBECC) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBED0) & 0x7FFF))
           + *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBED4) & 0x7FFF)))
          * flt_CBC3C;
      v39 = ((_WORD)v5 + (_WORD)dword_CBF14) & 0x7FFF;
      v40 = flt_CBCFC * *(float *)(v4 + 4 * v39);
      *(float *)&dword_CBFC8 = (flt_CBD08 * v38 + flt_CBD04 * *(float *)(v4 + 4 * v39)) * flt_CC064;
      *(float *)(v4 + 4 * (((_WORD)v5 + (_WORD)dword_CBF2C) & 0x7FFF)) = v38 * flt_CBD00 + v40;
      v41 = flt_CC064 * flt_CBBE8 + flt_CBBE4;
      flt_CC064 = v41;
      v44 = isnan(v41);
      v43 = v41 < 1.0;
      v45 = v41 == 1.0;
      if ( (v42 & 0x100) == 0 )
        flt_CC064 = 1.0;
      --v2;
      v3 += 8;
      v5 = ((_WORD)v5 - 1) & 0x7FFF;
    }
    while ( v2 != 0 );
    dword_CC848 = v5;
  }
}

