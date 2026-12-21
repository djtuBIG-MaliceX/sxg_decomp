// sub_1345A @ 0x1345a size 0xb5
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_1345A(int a1)
{
  int v1; // edx
  _DWORD v3[74]; // [esp+4h] [ebp-128h] BYREF

  if ( (*(_BYTE *)(a1 + 17) & 2) != 0 )
    return sub_12E9C((_DWORD *)a1, 513);
  v1 = sub_12908((_DWORD *)a1, 0x128u, 2);
  if ( v1 >= 0 )
  {
    memset(v3, 0, sizeof(v3));
    v3[0] = -827938812;
    v3[1] = 1338969868;
    v3[2] = 315363251;
    v3[3] = -2009162287;
    v3[4] = 5;
    v3[5] = 0x7FFFFFFF;
    v3[6] = 1000;
    v3[7] = 1000;
    v3[8] = 2;
    qmemcpy(&v3[10], L"Microsoft DDK Kernel DLS Synthesizer", 0x4Au);
    qmemcpy(*(void **)(a1 + 32), v3, 296);
    *(_DWORD *)(a1 + 28) = 296;
  }
  return v1;
}

