// sub_3B385 @ 0x3b385 size 0x43
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_3B385(int a1)
{
  sub_3B269(a1);
  sub_3CDAB(a1 + 256, *(_DWORD *)(a1 + 280), *(unsigned __int8 *)(a1 + 298));
  (*(void (__stdcall **)(int))(*(_DWORD *)(a1 + 276) + 4))(a1);
  return sub_333D2(*(unsigned __int8 *)(a1 + 327));
}

