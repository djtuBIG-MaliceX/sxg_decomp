// sub_33335 @ 0x33335 size 0x60
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
unsigned __int8 sub_33335()
{
  unsigned __int8 v0; // al
  char *v1; // ecx
  char v2; // bl
  int v3; // edx
  unsigned __int8 result; // al
  char *v5; // ecx
  char v6; // bl
  int v7; // edx

  qmemcpy(byte_CF180, unk_4FFB4, 20);
  v0 = 0;
  v1 = (char *)&unk_4FFC8;
  do
  {
    v2 = *v1;
    v3 = (unsigned __int8)(v0 + 20);
    ++v0;
    ++v1;
    byte_CF180[v3] = v2;
  }
  while ( v0 < 0x15u );
  result = 0;
  v5 = (char *)&unk_4FFE0;
  do
  {
    v6 = *v5;
    v7 = (unsigned __int8)(result + 41);
    ++result;
    ++v5;
    byte_CF180[v7] = v6;
  }
  while ( result < 0x27u );
  *(_DWORD *)&byte_CF170 = 1073742852;
  *(_DWORD *)&byte_CF174 = 64;
  *(_DWORD *)&byte_CF178 = 138412034;
  *(_DWORD *)&byte_CF17C = 1246032;
  return result;
}

