// sub_12528 @ 0x12528 size 0x30
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
BOOL __stdcall sub_12528(_DWORD *a1, _DWORD *a2)
{
  return *a1 == *a2 && a1[1] == a2[1] && a1[2] == a2[2] && a1[3] == a2[3];
}

