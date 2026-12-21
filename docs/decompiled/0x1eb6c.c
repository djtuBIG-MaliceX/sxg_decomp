// sub_1EB6C @ 0x1eb6c size 0x6e
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_1EB6C(unsigned __int16 a1, unsigned __int16 a2, unsigned __int8 *a3)
{
  char v3; // dl
  _BYTE *v5; // esi
  int v6; // edi
  int v7; // eax
  __int16 v8; // bx
  __int16 result; // ax
  unsigned __int8 *v10; // ecx
  int v11; // edi
  int v12; // edi
  bool v13; // zf
  int v14; // [esp+18h] [ebp+Ch]

  v3 = byte_4B4D8[a1];
  v5 = (char *)&unk_4B520 + 4 * a2;
  v14 = 4;
  do
  {
    v6 = *a3;
    v7 = 2 * (unsigned __int8)(v3 + *v5);
    v8 = word_4BE8A[v7];
    result = word_4BE88[v7];
    ++v5;
    v10 = a3 + 1;
    word_CB910[v6] = v8;
    v11 = *v10++;
    word_CB910[v11] = result;
    v12 = *v10;
    a3 = v10 + 1;
    v13 = v14-- == 1;
    word_CB910[v12] = result;
  }
  while ( !v13 );
  return result;
}

