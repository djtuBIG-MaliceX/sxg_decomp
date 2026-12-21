// sub_3C8AC @ 0x3c8ac size 0x55
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
__int16 __stdcall sub_3C8AC(int a1)
{
  __int16 result; // ax

  sub_3952A(a1);
  sub_39545(a1);
  sub_394E7(*(_DWORD *)(a1 + 36), (_DWORD *)a1);
  sub_39107(*(_WORD *)a1);
  *(_BYTE *)(a1 + 125) = -1;
  *(_BYTE *)(a1 + 126) = -1;
  *(_BYTE *)(a1 + 127) = 0;
  *(_BYTE *)(a1 + 128) = 0;
  *(_BYTE *)(a1 + 134) = 0;
  *(_BYTE *)(a1 + 135) = 0;
  result = *(_WORD *)(a1 + 130);
  *(_WORD *)(a1 + 130) = -1;
  return result;
}

