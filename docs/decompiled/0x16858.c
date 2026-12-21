// sub_16858 @ 0x16858 size 0x10a
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
_DWORD *__stdcall sub_16858(int a1, int a2)
{
  _DWORD *result; // eax
  char *v3; // esi
  int v4; // ecx
  char v5; // bl
  char v6; // dl
  int v7; // ecx
  int v8; // edi
  bool v9; // zf
  BOOL v10; // edx
  int v11; // ecx
  int v12; // ecx
  char v13; // dl
  int v14; // ecx
  char v15; // dl
  int v16; // ecx

  result = *(_DWORD **)((char *)&dword_6B030[a2] + a1);
  v3 = &byte_6D030[256 * (a2 >> 5) + (a2 & 0x1F) + a1];
  v4 = result[17];
  v5 = 0x80;
  if ( v4 == result[18] )
    v6 = 0x80;
  else
    v6 = 0;
  *v3 = v6 | (v4 >> 20);
  v7 = result[68];
  result[67] = result[v7 + 72];
  v8 = result[v7 + 69];
  v9 = result[16] == v8;
  result[66] = v8;
  v10 = v7 == 0;
  if ( v7 == 2 )
  {
    LOBYTE(v11) = -1;
  }
  else
  {
    v11 = *((unsigned __int8 *)result + 272) | (v9 ? 0x80 : 0);
    v5 = 0x80;
  }
  v3[32] = v11;
  v3[64] = (!v9 ? 0 : 0x40) | (v10 ? 0 : 0x80) | ((int)result[30] >> 5);
  v12 = result[19];
  if ( v12 == result[61] )
    v13 = 0x80;
  else
    v13 = 0;
  v3[96] = v13 | (v12 >> 2);
  v14 = result[20];
  if ( v14 == result[62] )
    v15 = 0x80;
  else
    v15 = 0;
  v3[128] = v15 | (v14 >> 2);
  v16 = result[21];
  if ( v16 != result[63] )
    v5 = 0;
  v3[160] = v5 | (v16 >> 2);
  return result;
}

