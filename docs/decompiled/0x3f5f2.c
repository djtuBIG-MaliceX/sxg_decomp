// sub_3F5F2 @ 0x3f5f2 size 0x191
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3F5F2(__int16 a1, unsigned __int16 a2)
{
  int v2; // esi
  double v3; // st7
  unsigned __int16 v4; // si
  int v5; // esi
  float v7; // [esp+0h] [ebp-20h]
  float v8; // [esp+0h] [ebp-20h]
  float v9; // [esp+0h] [ebp-20h]
  float v10; // [esp+4h] [ebp-1Ch]
  float v11; // [esp+4h] [ebp-1Ch]
  float v12; // [esp+4h] [ebp-1Ch]
  float v13; // [esp+4h] [ebp-1Ch]
  float v14; // [esp+10h] [ebp-10h]
  float v15; // [esp+14h] [ebp-Ch]
  float v16; // [esp+18h] [ebp-8h]
  float v17; // [esp+1Ch] [ebp-4h]
  float v18; // [esp+28h] [ebp+8h]

  sub_27F76(1);
  if ( a1 != 0 )
  {
    v2 = 8 * a2;
    v7 = (float)(unsigned __int16)word_4FC2A[v2];
    v14 = -sub_27FDC(v7, 1024.0);
    v8 = (float)(unsigned __int16)word_4FC2E[v2];
    v3 = -sub_27FDC(v8, 1024.0);
    v15 = v3;
    v16 = 0.5 - v14;
    v17 = 0.5 - v3;
  }
  else
  {
    v15 = 0.5;
    v14 = 0.5;
    v17 = 0.0;
    v16 = 0.0;
  }
  v4 = dword_F48E0 & 0x7FFF;
  v9 = (float)(HIWORD(dword_F48E0) & 0x7FFF);
  v18 = sub_27FDC(v9, 127.0);
  v5 = v4;
  v10 = (double)*(__int16 *)((char *)&unk_4FBF0 - v5 * 2) * v18 * v14;
  unk_F4710 = sub_27FAD(v10) & 0x3FF;
  v11 = (double)word_4FAF0[v5] * v18 * v15;
  unk_F4728 = sub_27FAD(v11) & 0x3FF;
  v12 = (double)*(__int16 *)((char *)&unk_4FBF0 - v5 * 2) * v18 * v16;
  unk_F470E = sub_27FAD(v12);
  v13 = (double)word_4FAF0[v5] * v18 * v17;
  unk_F4726 = sub_27FAD(v13);
  return sub_27F76(0);
}

