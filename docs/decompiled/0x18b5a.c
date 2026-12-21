// sub_18B5A @ 0x18b5a size 0x123
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_18B5A(float *a1, _DWORD *a2, float *a3, int a4)
{
  _DWORD *v4; // ecx
  float *v7; // ebx
  double v8; // st7
  double v9; // st7
  float *v10; // esi
  double v11; // st7
  double v12; // st7
  double v13; // st7
  double v14; // st7
  float v16; // [esp+0h] [ebp-14h]
  float v17; // [esp+0h] [ebp-14h]
  float v18; // [esp+0h] [ebp-14h]
  float v19; // [esp+0h] [ebp-14h]
  float v20; // [esp+0h] [ebp-14h]
  float v21; // [esp+0h] [ebp-14h]
  int v22; // [esp+1Ch] [ebp+8h]

  sub_27F76(1);
  v4 = a2;
  v7 = (float *)a2;
  if ( a4 >> 2 != 0 )
  {
    v22 = a4 >> 2;
    do
    {
      v8 = *v7 * 3.0 + *a1;
      v16 = v8;
      sub_27FDC(v16, 4.0);
      *a3 = v8;
      v9 = v7[1] * 3.0 + a1[1];
      v17 = v9;
      sub_27FDC(v17, 4.0);
      a3[1] = v9;
      v10 = a3 + 2;
      v11 = *a1 + *v7;
      v18 = v11;
      sub_27FDC(v18, 2.0);
      *v10 = v11;
      v12 = a1[1] + v7[1];
      v19 = v12;
      sub_27FDC(v19, 2.0);
      v10[1] = v12;
      v10 += 2;
      v13 = *a1 * 3.0 + *v7;
      v20 = v13;
      sub_27FDC(v20, 4.0);
      *v10 = v13;
      v14 = a1[1] * 3.0 + v7[1];
      v21 = v14;
      sub_27FDC(v21, 4.0);
      v10[1] = v14;
      v10 += 2;
      *v10 = *a1;
      v10[1] = a1[1];
      v7 = a1;
      a1 += 2;
      a3 = v10 + 2;
      --v22;
    }
    while ( v22 != 0 );
    v4 = a2;
  }
  *v4 = *(_DWORD *)v7;
  v4[1] = *((_DWORD *)v7 + 1);
  return sub_27F76(0);
}

