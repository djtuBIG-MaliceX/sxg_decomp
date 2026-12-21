// sub_1ECA6 @ 0x1eca6 size 0x18e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1ECA6(__int16 a1, unsigned __int16 a2)
{
  int v2; // esi
  double v3; // st7
  double v4; // st7
  double v5; // st7
  double v6; // st7
  unsigned __int16 v7; // si
  int v8; // esi
  __int16 result; // ax
  float v10; // [esp+0h] [ebp-24h]
  float v11; // [esp+0h] [ebp-24h]
  float v12; // [esp+0h] [ebp-24h]
  float v13; // [esp+4h] [ebp-20h]
  float v14; // [esp+4h] [ebp-20h]
  float v15; // [esp+4h] [ebp-20h]
  float v16; // [esp+4h] [ebp-20h]
  float v17; // [esp+14h] [ebp-10h]
  float v18; // [esp+18h] [ebp-Ch]
  float v19; // [esp+1Ch] [ebp-8h]
  float v20; // [esp+20h] [ebp-4h]
  float v21; // [esp+2Ch] [ebp+8h]

  if ( a1 != 0 )
  {
    v2 = 8 * a2;
    v3 = (double)(unsigned __int16)word_4B602[v2];
    v10 = v3;
    sub_27FDC(v10, 1024.0);
    v17 = -v3;
    v4 = (double)(unsigned __int16)word_4B606[v2];
    v11 = v4;
    sub_27FDC(v11, 1024.0);
    v5 = -v4;
    v18 = v5;
    v19 = 0.5 - v17;
    v20 = 0.5 - v5;
  }
  else
  {
    v18 = 0.5;
    v17 = 0.5;
    v20 = 0.0;
    v19 = 0.0;
  }
  v6 = (double)(HIWORD(dword_CBB70) & 0x7FFF);
  v7 = dword_CBB70 & 0x7FFF;
  v12 = v6;
  sub_27FDC(v12, 127.0);
  v21 = v6;
  v8 = v7;
  v13 = (double)*(__int16 *)((char *)&unk_4BA10 - v8 * 2) * v21 * v17;
  word_CB910[(unsigned __int8)a98hgfetsrq[8]] = sub_27FAD(v13) & 0x3FF;
  v14 = (double)word_4B910[v8] * v21 * v18;
  word_CB910[(unsigned __int8)a98hgfetsrq[12]] = sub_27FAD(v14) & 0x3FF;
  v15 = (double)*(__int16 *)((char *)&unk_4BA10 - v8 * 2) * v21 * v19;
  word_CB910[(unsigned __int8)a98hgfetsrq[9]] = sub_27FAD(v15) & 0x3FF;
  v16 = (double)word_4B910[v8] * v21 * v20;
  result = sub_27FAD(v16) & 0x3FF;
  word_CB910[(unsigned __int8)a98hgfetsrq[13]] = result;
  return result;
}

