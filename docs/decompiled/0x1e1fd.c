// sub_1E1FD @ 0x1e1fd size 0x434
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
char __stdcall sub_1E1FD(unsigned __int8 a1)
{
  __int16 v1; // ax
  double v2; // st7
  double v3; // st7
  __int16 *v4; // ecx
  double v5; // st7
  double v6; // st7
  double v7; // st7
  double v8; // st7
  float v10; // [esp+0h] [ebp-10h]
  float v11; // [esp+0h] [ebp-10h]
  float v12; // [esp+0h] [ebp-10h]
  float v13; // [esp+0h] [ebp-10h]
  float v14; // [esp+0h] [ebp-10h]
  float v15; // [esp+0h] [ebp-10h]
  float v16; // [esp+4h] [ebp-Ch]
  float v17; // [esp+4h] [ebp-Ch]
  float v18; // [esp+4h] [ebp-Ch]
  float v19; // [esp+4h] [ebp-Ch]
  float v20; // [esp+4h] [ebp-Ch]
  float v21; // [esp+4h] [ebp-Ch]
  float v22; // [esp+4h] [ebp-Ch]
  float v23; // [esp+4h] [ebp-Ch]
  float v24; // [esp+4h] [ebp-Ch]
  float v25; // [esp+4h] [ebp-Ch]
  float v26; // [esp+4h] [ebp-Ch]
  float v27; // [esp+4h] [ebp-Ch]
  float v28; // [esp+4h] [ebp-Ch]
  float v29; // [esp+4h] [ebp-Ch]
  float v30; // [esp+4h] [ebp-Ch]
  float v31; // [esp+Ch] [ebp-4h]
  float v32; // [esp+Ch] [ebp-4h]
  float v33; // [esp+Ch] [ebp-4h]
  float v34; // [esp+18h] [ebp+8h]
  float v35; // [esp+18h] [ebp+8h]
  float v36; // [esp+18h] [ebp+8h]

  LOBYTE(v1) = a1;
  if ( a1 > 8u )
  {
    if ( a1 == 9 )
    {
      sub_1E1FD(5);
      if ( word_CBB82 == 1 )
      {
        unk_CB91E = 662;
        unk_CB918 = 662;
      }
      else
      {
        unk_CB91E = 896;
        unk_CB918 = 896;
      }
      LOBYTE(v1) = sub_193A4(2, COERCE_FLOAT(9));
    }
    else if ( a1 == 255 )
    {
      byte_CBB93 = 1;
      sub_1E1FD(0);
      sub_1E1FD(2);
      LOBYTE(v1) = sub_1E1FD(9);
      byte_CBB93 = 0;
    }
  }
  else if ( a1 >= 5u )
  {
    v4 = (__int16 *)((char *)&unk_4BA10 - 2 * (unsigned __int16)word_CBB7A);
    v20 = 127.0;
    if ( word_CBB82 == 1 )
    {
      v5 = (double)*v4;
      v12 = v5;
      sub_27FDC(v12, v20);
      v35 = v5;
      v6 = (double)word_4B910[(unsigned __int16)word_CBB7A];
      v13 = v6;
      sub_27FDC(v13, 127.0);
      v32 = v6;
      v21 = (double)(unsigned __int16)word_CBB7C * v35;
      word_CB940 = sub_27FAD(v21);
      v22 = (double)(unsigned __int16)word_CBB7C * v32;
      word_CB92E = sub_27FAD(v22);
      v23 = (double)(unsigned __int16)word_CBB7E * v35;
      word_CB938 = (__int16)sub_27FAD(v23) >> 2;
      v24 = (double)(unsigned __int16)word_CBB7E * v32;
      word_CB93A = (__int16)sub_27FAD(v24) >> 2;
      v25 = (double)(unsigned __int16)word_CBB80 * v35;
      word_CB916 = (__int16)sub_27FAD(v25) >> 1;
      v26 = (double)(unsigned __int16)word_CBB80 * v32;
      v1 = (__int16)sub_27FAD(v26) >> 1;
    }
    else
    {
      v7 = (double)*v4 * (double)(unsigned __int16)word_CBB7C;
      v14 = v7;
      sub_27FDC(v14, v20);
      v36 = v7;
      v8 = (double)word_4B910[(unsigned __int16)word_CBB7A] * (double)(unsigned __int16)word_CBB7C;
      v15 = v8;
      sub_27FDC(v15, 127.0);
      v33 = v8;
      word_CB940 = sub_27FAD(v36);
      word_CB92E = sub_27FAD(v33);
      sub_27FDC(v36, 179.61f);
      sub_27FDC(v33, 179.61f);
      v27 = (double)(unsigned __int16)word_CBB7E * v36;
      word_CB938 = (__int16)sub_27FAD(v27) >> 1;
      v28 = (double)(unsigned __int16)word_CBB7E * v33;
      word_CB93A = (__int16)sub_27FAD(v28) >> 1;
      v29 = (double)(unsigned __int16)word_CBB80 * v36;
      word_CB916 = sub_27FAD(v29);
      v30 = (double)(unsigned __int16)word_CBB80 * v33;
      v1 = sub_27FAD(v30);
    }
    word_CB91C = v1;
  }
  else if ( a1 <= 1u )
  {
    LOBYTE(v1) = sub_1ECA6(dword_CBB26 & 0xFFFF7FFF, (unsigned __int16)word_4BE20[(unsigned __int8)dword_CB909]);
  }
  else if ( a1 <= 4u )
  {
    v2 = (double)*((__int16 *)&unk_4BA10 - (unsigned __int16)word_CBB74);
    v10 = v2;
    sub_27FDC(v10, 127.0);
    v34 = v2;
    v3 = (double)word_4B910[(unsigned __int16)word_CBB74];
    v11 = v3;
    sub_27FDC(v11, 127.0);
    v31 = v3;
    v16 = (double)(unsigned __int16)word_CBB76 * v34;
    word_CB93E = sub_27FAD(v16);
    v17 = (double)(unsigned __int16)word_CBB76 * v31;
    word_CB92C = sub_27FAD(v17);
    v18 = (double)(unsigned __int16)word_CBB78 * v34;
    word_CB934 = (__int16)sub_27FAD(v18) >> 2;
    v19 = (double)(unsigned __int16)word_CBB78 * v31;
    v1 = (__int16)sub_27FAD(v19) >> 2;
    word_CB936 = v1;
  }
  return v1;
}

