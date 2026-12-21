// sub_13556 @ 0x13556 size 0x3f
// IDA 9.5 Hex-Rays pseudocode (not valid C syntax necessarily)
//
int __stdcall sub_13556(_DWORD *a1, int a2, POOL_TYPE PoolType)
{
  _DWORD *v3; // eax
  _DWORD *v4; // eax

  v3 = sub_10876(0x3Cu, PoolType, 0x704D6D44u);
  if ( v3 != nullptr )
    v4 = sub_1352C(v3, a2);
  else
    v4 = nullptr;
  if ( v4 == nullptr )
    return -1073741670;
  *a1 = v4;
  (*(void (__stdcall **)(_DWORD *))(*v4 + 4))(v4);
  return 0;
}

