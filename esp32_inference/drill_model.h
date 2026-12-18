#ifndef DRILL_MODEL_H
#define DRILL_MODEL_H
#include <stdint.h>

static inline int drill_model_predict_tree_0(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[4] <= 177.240005f) {
      if (f[0] <= 2548.599976f) {
        if (f[0] <= 2537.400024f) {
          return 0;
        } else {
          if (f[1] <= 0.209500f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 0;
      }
    } else {
      if (f[5] <= 58.800001f) {
        if (f[2] <= 1262.550049f) {
          if (f[0] <= 2518.250000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[0] <= 2667.900024f) {
      if (f[4] <= 269.419998f) {
        if (f[5] <= 41.450001f) {
          if (f[0] <= 2607.299927f) {
            if (f[1] <= 0.388500f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 62.800001f) {
            if (f[4] <= 254.394997f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        if (f[4] <= 293.619995f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      if (f[4] <= 211.610001f) {
        if (f[4] <= 171.785004f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        if (f[0] <= 2671.400024f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_1(const float *f) {
  if (f[5] <= 42.450001f) {
    if (f[4] <= 184.110001f) {
      if (f[0] <= 2585.100098f) {
        if (f[0] <= 2562.250000f) {
          return 0;
        } else {
          if (f[5] <= 37.200001f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 0;
      }
    } else {
      if (f[0] <= 2544.849976f) {
        return 1;
      } else {
        return 1;
      }
    }
  } else {
    if (f[0] <= 2523.400024f) {
      if (f[1] <= -0.126500f) {
        return 2;
      } else {
        if (f[5] <= 55.350000f) {
          return 1;
        } else {
          if (f[4] <= 294.909988f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[5] <= 57.549999f) {
        if (f[2] <= 1350.349976f) {
          if (f[0] <= 2524.700073f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        if (f[0] <= 2604.000000f) {
          if (f[3] <= 10795.000000f) {
            return 2;
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 220.790001f) {
            if (f[4] <= 193.895004f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_2(const float *f) {
  if (f[4] <= 240.254997f) {
    if (f[5] <= 42.049999f) {
      if (f[5] <= 39.450001f) {
        if (f[2] <= 1292.750000f) {
          if (f[1] <= 0.282500f) {
            return 0;
          } else {
            if (f[0] <= 2563.400024f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 185.389999f) {
          if (f[0] <= 2540.550049f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1260.250000f) {
        if (f[0] <= 2500.200073f) {
          return 1;
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 61.400000f) {
          if (f[2] <= 1269.500000f) {
            if (f[5] <= 47.099998f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.384500f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 52.400000f) {
      return 1;
    } else {
      if (f[2] <= 1295.949951f) {
        return 2;
      } else {
        if (f[1] <= 0.919500f) {
          if (f[1] <= 0.889500f) {
            if (f[3] <= 12192.000000f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_3(const float *f) {
  if (f[5] <= 42.750000f) {
    if (f[0] <= 2590.800049f) {
      if (f[4] <= 192.149994f) {
        if (f[0] <= 2536.150024f) {
          return 0;
        } else {
          if (f[2] <= 1268.900024f) {
            return 0;
          } else {
            if (f[5] <= 40.850000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        return 1;
      }
    } else {
      if (f[4] <= 204.169998f) {
        return 1;
      } else {
        return 1;
      }
    }
  } else {
    if (f[1] <= 0.126000f) {
      if (f[1] <= 0.106000f) {
        if (f[3] <= 10388.500000f) {
          if (f[3] <= 9948.500000f) {
            if (f[2] <= 1247.700012f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          if (f[3] <= 14658.000000f) {
            if (f[4] <= 249.940002f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[1] <= 0.847500f) {
        if (f[4] <= 263.344986f) {
          if (f[4] <= 240.014999f) {
            if (f[0] <= 2644.400024f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[2] <= 1311.500000f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 53.100000f) {
          return 1;
        } else {
          if (f[2] <= 1345.250000f) {
            if (f[4] <= 256.294991f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_4(const float *f) {
  if (f[5] <= 59.100000f) {
    if (f[2] <= 1269.350037f) {
      if (f[0] <= 2517.099976f) {
        if (f[5] <= 45.000000f) {
          if (f[1] <= -0.155000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 170.264999f) {
          if (f[1] <= 0.176500f) {
            return 0;
          } else {
            if (f[3] <= 4755.500000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[1] <= 0.124000f) {
            return 1;
          } else {
            if (f[5] <= 52.799999f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    } else {
      if (f[2] <= 1281.850037f) {
        if (f[4] <= 161.620003f) {
          if (f[1] <= 0.247500f) {
            if (f[4] <= 133.224998f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 43.799999f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 38.650000f) {
          return 0;
        } else {
          if (f[4] <= 284.864990f) {
            if (f[0] <= 2662.000000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      }
    }
  } else {
    if (f[4] <= 221.000000f) {
      return 2;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_5(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[5] <= 45.949999f) {
      if (f[2] <= 1269.649963f) {
        if (f[4] <= 196.705002f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[0] <= 2541.550049f) {
          if (f[4] <= 116.905003f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 129.195000f) {
            return 0;
          } else {
            return 0;
          }
        }
      }
    } else {
      if (f[5] <= 53.800001f) {
        return 1;
      } else {
        if (f[1] <= 0.140500f) {
          if (f[5] <= 58.800001f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 59.049999f) {
      if (f[5] <= 39.200001f) {
        if (f[4] <= 147.599998f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 258.279991f) {
          if (f[0] <= 2561.149902f) {
            if (f[4] <= 170.849998f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 1.107000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[4] <= 188.550003f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_6(const float *f) {
  if (f[4] <= 243.584999f) {
    if (f[4] <= 161.419998f) {
      if (f[0] <= 2571.049927f) {
        if (f[5] <= 45.450001f) {
          if (f[1] <= 0.197500f) {
            return 0;
          } else {
            if (f[0] <= 2537.449951f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[0] <= 2591.300049f) {
          if (f[1] <= 0.416500f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.771500f) {
            if (f[5] <= 43.550001f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1258.250000f) {
        if (f[4] <= 177.255005f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 59.049999f) {
          if (f[2] <= 1266.399963f) {
            if (f[4] <= 189.099998f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[3] <= 4759.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 269.419998f) {
      if (f[2] <= 1308.599976f) {
        return 1;
      } else {
        if (f[5] <= 58.050001f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[0] <= 2536.450073f) {
        return 2;
      } else {
        if (f[5] <= 55.699999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_7(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[4] <= 161.830002f) {
      if (f[1] <= 0.308000f) {
        if (f[1] <= 0.197500f) {
          return 0;
        } else {
          if (f[2] <= 1268.900024f) {
            if (f[5] <= 35.600000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 39.250000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[5] <= 39.250000f) {
          return 0;
        } else {
          if (f[3] <= 14377.500000f) {
            return 1;
          } else {
            return 0;
          }
        }
      }
    } else {
      if (f[4] <= 285.154999f) {
        if (f[5] <= 39.699999f) {
          if (f[1] <= 0.220000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.071000f) {
            return 1;
          } else {
            if (f[0] <= 2571.650024f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 188.645004f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_8(const float *f) {
  if (f[4] <= 250.080002f) {
    if (f[0] <= 2551.500000f) {
      if (f[4] <= 176.605003f) {
        if (f[5] <= 45.200001f) {
          if (f[2] <= 1268.250000f) {
            return 0;
          } else {
            if (f[1] <= 0.204500f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 42.250000f) {
          return 1;
        } else {
          if (f[1] <= 0.118000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[1] <= 0.915500f) {
        if (f[4] <= 127.270000f) {
          if (f[1] <= 0.424500f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[2] <= 1289.900024f) {
            if (f[4] <= 145.080002f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2644.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[4] <= 186.084999f) {
          return 1;
        } else {
          if (f[4] <= 211.550003f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  } else {
    if (f[4] <= 269.419998f) {
      if (f[2] <= 1336.799988f) {
        return 1;
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1269.049988f) {
        return 2;
      } else {
        if (f[0] <= 2633.849976f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_9(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[4] <= 158.355003f) {
      if (f[5] <= 43.550001f) {
        if (f[0] <= 2580.600098f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 55.300001f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 62.800001f) {
        if (f[4] <= 176.994995f) {
          if (f[5] <= 41.850000f) {
            if (f[2] <= 1270.349976f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 246.044998f) {
            if (f[5] <= 40.600000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[0] <= 2535.349976f) {
      return 2;
    } else {
      if (f[1] <= 0.752000f) {
        return 1;
      } else {
        if (f[2] <= 1333.150024f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_10(const float *f) {
  if (f[4] <= 250.174995f) {
    if (f[4] <= 161.480003f) {
      if (f[1] <= 0.329500f) {
        if (f[0] <= 2532.349976f) {
          return 0;
        } else {
          if (f[5] <= 41.750000f) {
            return 0;
          } else {
            return 1;
          }
        }
      } else {
        if (f[0] <= 2581.700073f) {
          if (f[5] <= 39.950001f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 152.909996f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1335.300049f) {
        if (f[0] <= 2520.349976f) {
          if (f[2] <= 1246.300049f) {
            return 0;
          } else {
            if (f[0] <= 2512.699951f) {
              return 1;
            } else {
              return 0;
            }
          }
        } else {
          if (f[4] <= 239.834999f) {
            if (f[1] <= 0.177500f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 269.535004f) {
      if (f[0] <= 2692.300049f) {
        return 1;
      } else {
        return 2;
      }
    } else {
      if (f[0] <= 2538.050049f) {
        return 2;
      } else {
        if (f[1] <= 0.753500f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_11(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[4] <= 163.019997f) {
      if (f[5] <= 43.650002f) {
        if (f[1] <= 0.441000f) {
          if (f[2] <= 1286.299988f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[2] <= 1283.450012f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1337.200012f) {
        if (f[5] <= 39.699999f) {
          if (f[4] <= 190.709999f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 270.850006f) {
            if (f[2] <= 1331.549988f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        if (f[3] <= 13302.000000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[2] <= 1271.849976f) {
      return 2;
    } else {
      if (f[0] <= 2629.500000f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_12(const float *f) {
  if (f[2] <= 1275.750000f) {
    if (f[2] <= 1259.700012f) {
      if (f[3] <= 14099.000000f) {
        if (f[5] <= 45.150000f) {
          if (f[1] <= -0.155000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[3] <= 10352.500000f) {
            if (f[0] <= 2508.949951f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            if (f[3] <= 13569.000000f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      } else {
        if (f[4] <= 205.560005f) {
          if (f[4] <= 128.069996f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[4] <= 167.115005f) {
        if (f[0] <= 2544.949951f) {
          if (f[0] <= 2536.500000f) {
            return 0;
          } else {
            if (f[0] <= 2537.799927f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[2] <= 1274.099976f) {
            if (f[5] <= 35.350000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[4] <= 270.739990f) {
          if (f[4] <= 176.379997f) {
            return 1;
          } else {
            if (f[0] <= 2542.649902f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[2] <= 1328.750000f) {
      if (f[5] <= 39.200001f) {
        if (f[0] <= 2585.100098f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 263.344986f) {
          if (f[1] <= 0.780500f) {
            if (f[1] <= 0.329500f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.806500f) {
              return 2;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[2] <= 1360.250000f) {
        if (f[2] <= 1333.850037f) {
          if (f[0] <= 2662.900024f) {
            return 2;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 1.094000f) {
            if (f[5] <= 58.049999f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            if (f[4] <= 307.154999f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_13(const float *f) {
  if (f[2] <= 1275.550049f) {
    if (f[4] <= 228.075005f) {
      if (f[0] <= 2539.099976f) {
        if (f[2] <= 1260.250000f) {
          if (f[1] <= -0.128500f) {
            if (f[5] <= 36.949999f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[4] <= 170.559998f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[3] <= 11835.000000f) {
            if (f[2] <= 1268.250000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[3] <= 13487.000000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[3] <= 14591.000000f) {
          if (f[4] <= 161.620003f) {
            if (f[5] <= 38.949999f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[4] <= 207.860001f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 0;
        }
      }
    } else {
      if (f[5] <= 53.750000f) {
        return 1;
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 253.445000f) {
      if (f[4] <= 147.685005f) {
        if (f[5] <= 41.900002f) {
          if (f[2] <= 1286.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 59.000000f) {
          if (f[5] <= 39.650000f) {
            return 1;
          } else {
            if (f[1] <= 0.387500f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 63.550001f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[0] <= 2655.599976f) {
        return 1;
      } else {
        if (f[1] <= 0.899000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_14(const float *f) {
  if (f[1] <= 0.283000f) {
    if (f[0] <= 2519.299927f) {
      if (f[3] <= 13340.500000f) {
        if (f[4] <= 194.875000f) {
          return 0;
        } else {
          if (f[4] <= 293.054993f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[2] <= 1238.099976f) {
          return 0;
        } else {
          if (f[5] <= 59.100000f) {
            if (f[4] <= 152.150002f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[2] <= 1270.349976f) {
        if (f[1] <= 0.152500f) {
          if (f[2] <= 1262.750000f) {
            if (f[1] <= 0.125500f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[1] <= 0.144000f) {
              return 2;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 41.299999f) {
            return 0;
          } else {
            if (f[0] <= 2533.099976f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[0] <= 2546.500000f) {
          if (f[4] <= 155.540001f) {
            return 0;
          } else {
            if (f[4] <= 210.994995f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[4] <= 161.620003f) {
            return 0;
          } else {
            return 1;
          }
        }
      }
    }
  } else {
    if (f[2] <= 1330.700012f) {
      if (f[1] <= 0.343500f) {
        if (f[1] <= 0.306500f) {
          if (f[2] <= 1277.900024f) {
            return 1;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 44.100000f) {
            return 0;
          } else {
            return 1;
          }
        }
      } else {
        if (f[4] <= 122.245003f) {
          return 0;
        } else {
          if (f[0] <= 2644.599976f) {
            if (f[2] <= 1310.050049f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 58.050001f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[2] <= 1345.250000f) {
        if (f[4] <= 258.224991f) {
          if (f[5] <= 51.650000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        if (f[5] <= 53.650000f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_15(const float *f) {
  if (f[4] <= 250.080002f) {
    if (f[1] <= 0.282500f) {
      if (f[5] <= 43.150002f) {
        if (f[5] <= 39.450001f) {
          return 0;
        } else {
          if (f[3] <= 11835.000000f) {
            if (f[0] <= 2521.900024f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2499.250000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[5] <= 54.850000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1361.000000f) {
        if (f[4] <= 133.084999f) {
          if (f[5] <= 41.100000f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2644.599976f) {
            if (f[4] <= 146.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 56.750000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[0] <= 2538.050049f) {
      return 2;
    } else {
      if (f[5] <= 52.700001f) {
        return 1;
      } else {
        if (f[4] <= 258.389999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_16(const float *f) {
  if (f[5] <= 59.050001f) {
    if (f[4] <= 161.480003f) {
      if (f[5] <= 43.650002f) {
        if (f[1] <= 0.195500f) {
          return 0;
        } else {
          if (f[4] <= 136.024994f) {
            return 0;
          } else {
            if (f[0] <= 2539.299927f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[2] <= 1284.950012f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 38.600000f) {
        if (f[0] <= 2534.250000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 285.154999f) {
          if (f[1] <= 0.105500f) {
            return 1;
          } else {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 188.550003f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_17(const float *f) {
  if (f[0] <= 2551.500000f) {
    if (f[4] <= 176.605003f) {
      if (f[0] <= 2537.300049f) {
        if (f[5] <= 41.750000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[3] <= 11231.000000f) {
          return 0;
        } else {
          if (f[3] <= 12677.000000f) {
            return 0;
          } else {
            if (f[5] <= 39.750000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      }
    } else {
      if (f[5] <= 55.250000f) {
        if (f[5] <= 43.100000f) {
          return 1;
        } else {
          if (f[0] <= 2524.700073f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1262.049988f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[0] <= 2657.500000f) {
      if (f[0] <= 2640.900024f) {
        if (f[0] <= 2579.850098f) {
          if (f[1] <= 0.420500f) {
            if (f[2] <= 1286.049988f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 57.000000f) {
            if (f[4] <= 138.775002f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[1] <= 0.787000f) {
          return 2;
        } else {
          return 1;
        }
      }
    } else {
      if (f[0] <= 2674.099976f) {
        if (f[5] <= 57.299999f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        if (f[5] <= 51.650000f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_18(const float *f) {
  if (f[4] <= 242.644997f) {
    if (f[2] <= 1275.750000f) {
      if (f[1] <= 0.128500f) {
        if (f[4] <= 177.240005f) {
          return 0;
        } else {
          if (f[5] <= 50.400000f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 42.750000f) {
          if (f[4] <= 167.150002f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 62.800001f) {
        if (f[1] <= 0.387500f) {
          if (f[2] <= 1285.099976f) {
            if (f[4] <= 142.754997f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 136.835007f) {
            return 1;
          } else {
            if (f[0] <= 2676.850098f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 266.744995f) {
      if (f[2] <= 1334.900024f) {
        if (f[0] <= 2620.650024f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      if (f[4] <= 282.904999f) {
        if (f[0] <= 2673.800049f) {
          return 2;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_19(const float *f) {
  if (f[2] <= 1274.350037f) {
    if (f[0] <= 2519.400024f) {
      if (f[4] <= 225.309998f) {
        if (f[5] <= 41.000000f) {
          return 0;
        } else {
          if (f[4] <= 179.145004f) {
            return 0;
          } else {
            return 1;
          }
        }
      } else {
        if (f[1] <= 0.050000f) {
          return 2;
        } else {
          if (f[1] <= 0.057500f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[2] <= 1263.299988f) {
        if (f[5] <= 46.400002f) {
          return 0;
        } else {
          if (f[5] <= 64.550001f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 42.950001f) {
          if (f[2] <= 1268.050049f) {
            return 0;
          } else {
            if (f[5] <= 39.449999f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[3] <= 9675.500000f) {
            return 1;
          } else {
            if (f[4] <= 185.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    }
  } else {
    if (f[5] <= 59.000000f) {
      if (f[0] <= 2695.449951f) {
        if (f[5] <= 39.200001f) {
          if (f[1] <= 0.460000f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[2] <= 1331.549988f) {
            if (f[4] <= 139.964996f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2675.450073f) {
              return 2;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[2] <= 1360.349976f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      if (f[1] <= 0.672000f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_20(const float *f) {
  if (f[1] <= 0.343500f) {
    if (f[1] <= 0.111500f) {
      if (f[4] <= 192.149994f) {
        if (f[5] <= 42.150000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= -0.126000f) {
          if (f[0] <= 2472.150024f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          if (f[0] <= 2517.099976f) {
            if (f[1] <= -0.014000f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            if (f[5] <= 66.600002f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[5] <= 42.750000f) {
        if (f[5] <= 39.400000f) {
          return 0;
        } else {
          if (f[1] <= 0.185500f) {
            return 0;
          } else {
            if (f[4] <= 129.495003f) {
              return 0;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[4] <= 342.669998f) {
          if (f[4] <= 164.864998f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[2] <= 1333.950012f) {
      if (f[4] <= 249.639999f) {
        if (f[5] <= 39.200001f) {
          if (f[1] <= 0.462000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.781500f) {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 55.900000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        if (f[5] <= 62.250000f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 51.000000f) {
        return 1;
      } else {
        if (f[5] <= 57.949999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_21(const float *f) {
  if (f[5] <= 42.750000f) {
    if (f[5] <= 39.750000f) {
      if (f[4] <= 174.889999f) {
        return 0;
      } else {
        return 1;
      }
    } else {
      if (f[1] <= 0.275000f) {
        if (f[2] <= 1245.549988f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[2] <= 1284.450012f) {
          return 1;
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[1] <= 0.126500f) {
      if (f[4] <= 220.629997f) {
        return 1;
      } else {
        if (f[4] <= 270.725006f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 57.549999f) {
        if (f[2] <= 1338.849976f) {
          if (f[4] <= 256.884995f) {
            if (f[2] <= 1269.500000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[3] <= 10627.500000f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[1] <= 0.600500f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_22(const float *f) {
  if (f[4] <= 250.080002f) {
    if (f[5] <= 42.450001f) {
      if (f[5] <= 39.450001f) {
        if (f[4] <= 183.409996f) {
          if (f[1] <= 0.448500f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[2] <= 1281.450012f) {
          if (f[0] <= 2535.500000f) {
            if (f[1] <= -0.045000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[0] <= 2546.700073f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 59.049999f) {
        if (f[5] <= 57.549999f) {
          if (f[0] <= 2519.900024f) {
            return 1;
          } else {
            if (f[4] <= 126.759998f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 0.784000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 52.700001f) {
      return 1;
    } else {
      if (f[2] <= 1332.000000f) {
        return 2;
      } else {
        if (f[1] <= 0.919500f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_23(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[5] <= 43.300001f) {
      if (f[0] <= 2541.099976f) {
        if (f[1] <= 0.119000f) {
          return 0;
        } else {
          if (f[1] <= 0.122500f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1273.450012f) {
          if (f[5] <= 38.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      }
    } else {
      if (f[5] <= 53.650002f) {
        return 1;
      } else {
        if (f[4] <= 235.889999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[0] <= 2667.900024f) {
      if (f[5] <= 58.950001f) {
        if (f[4] <= 145.125000f) {
          if (f[2] <= 1306.400024f) {
            if (f[1] <= 0.346500f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2572.050049f) {
            if (f[4] <= 158.180000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 252.604996f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1346.150024f) {
        if (f[3] <= 12497.000000f) {
          return 2;
        } else {
          if (f[5] <= 57.049999f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 57.199999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_24(const float *f) {
  if (f[1] <= 0.264500f) {
    if (f[0] <= 2519.299927f) {
      if (f[5] <= 44.400000f) {
        if (f[5] <= 41.000000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= 0.000000f) {
          if (f[1] <= -0.025000f) {
            return 2;
          } else {
            if (f[3] <= 13414.500000f) {
              return 2;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 42.650000f) {
        if (f[5] <= 40.250000f) {
          return 0;
        } else {
          if (f[5] <= 41.400000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1263.399963f) {
          if (f[4] <= 336.764999f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[0] <= 2532.049927f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    }
  } else {
    if (f[1] <= 1.016000f) {
      if (f[2] <= 1322.250000f) {
        if (f[1] <= 0.338500f) {
          if (f[5] <= 42.750000f) {
            if (f[4] <= 140.760002f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.431500f) {
            if (f[4] <= 147.890007f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 267.199997f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        if (f[0] <= 2646.800049f) {
          return 2;
        } else {
          if (f[1] <= 0.828000f) {
            return 1;
          } else {
            if (f[4] <= 258.279991f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 234.829994f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_25(const float *f) {
  if (f[0] <= 2552.299927f) {
    if (f[4] <= 176.379997f) {
      if (f[1] <= 0.201500f) {
        if (f[4] <= 168.815002f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 46.400000f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1261.650024f) {
        if (f[5] <= 58.800001f) {
          if (f[5] <= 49.549999f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        if (f[5] <= 56.750000f) {
          if (f[5] <= 53.050001f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[2] <= 1333.799988f) {
      if (f[4] <= 122.245003f) {
        if (f[4] <= 106.520000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 60.850000f) {
          if (f[1] <= 0.389500f) {
            if (f[3] <= 10925.000000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[2] <= 1330.700012f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[4] <= 200.330002f) {
        return 1;
      } else {
        if (f[4] <= 245.834999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_26(const float *f) {
  if (f[5] <= 42.750000f) {
    if (f[1] <= 0.505500f) {
      if (f[5] <= 40.250000f) {
        if (f[0] <= 2554.099976f) {
          return 0;
        } else {
          if (f[0] <= 2556.250000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1273.350037f) {
          if (f[4] <= 131.955002f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[0] <= 2560.250000f) {
            return 0;
          } else {
            return 1;
          }
        }
      }
    } else {
      return 1;
    }
  } else {
    if (f[4] <= 249.639999f) {
      if (f[5] <= 59.049999f) {
        if (f[0] <= 2521.500000f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        if (f[0] <= 2645.049927f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      if (f[4] <= 284.195007f) {
        if (f[1] <= 0.915500f) {
          if (f[5] <= 58.750000f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_27(const float *f) {
  if (f[4] <= 246.639999f) {
    if (f[5] <= 40.900000f) {
      if (f[2] <= 1295.449951f) {
        if (f[4] <= 176.650002f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        return 1;
      }
    } else {
      if (f[1] <= 0.114500f) {
        if (f[4] <= 167.330002f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 62.800001f) {
          if (f[0] <= 2550.050049f) {
            if (f[4] <= 158.805000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 256.294991f) {
      if (f[5] <= 58.750000f) {
        return 1;
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1269.049988f) {
        return 2;
      } else {
        if (f[0] <= 2639.150024f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_28(const float *f) {
  if (f[0] <= 2551.150024f) {
    if (f[1] <= 0.104500f) {
      if (f[4] <= 223.739998f) {
        if (f[0] <= 2499.450073f) {
          if (f[1] <= -0.016500f) {
            if (f[5] <= 39.900000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.092500f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1267.049988f) {
        if (f[5] <= 42.950001f) {
          if (f[4] <= 160.035004f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[3] <= 13787.000000f) {
            if (f[0] <= 2525.599976f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 42.750000f) {
          if (f[4] <= 135.889999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[1] <= 0.903000f) {
      if (f[5] <= 60.650002f) {
        if (f[5] <= 40.150000f) {
          if (f[0] <= 2591.450073f) {
            if (f[4] <= 150.690002f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 41.700001f) {
            if (f[4] <= 177.930000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[4] <= 232.969994f) {
        if (f[0] <= 2695.950073f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_29(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[4] <= 161.480003f) {
      if (f[1] <= 0.329500f) {
        if (f[2] <= 1277.500000f) {
          if (f[0] <= 2532.549927f) {
            return 0;
          } else {
            if (f[5] <= 41.900000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 39.300001f) {
          return 0;
        } else {
          if (f[5] <= 54.850000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1361.000000f) {
        if (f[2] <= 1258.199951f) {
          if (f[4] <= 177.255005f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 60.500000f) {
            if (f[2] <= 1260.700012f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[1] <= 0.227000f) {
      return 2;
    } else {
      if (f[0] <= 2666.299927f) {
        if (f[3] <= 4962.500000f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_30(const float *f) {
  if (f[4] <= 256.294991f) {
    if (f[2] <= 1276.149963f) {
      if (f[4] <= 169.775002f) {
        if (f[3] <= 11655.500000f) {
          return 0;
        } else {
          if (f[1] <= 0.191000f) {
            return 0;
          } else {
            if (f[1] <= 0.206500f) {
              return 1;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[1] <= 0.105500f) {
          return 1;
        } else {
          if (f[1] <= 0.228000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1361.000000f) {
        if (f[0] <= 2644.400024f) {
          if (f[4] <= 140.080002f) {
            if (f[5] <= 41.000000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 145.125000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[2] <= 1325.750000f) {
            return 2;
          } else {
            if (f[2] <= 1329.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1267.699951f) {
      return 2;
    } else {
      if (f[0] <= 2613.500000f) {
        return 1;
      } else {
        if (f[5] <= 57.500000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_31(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[1] <= 0.228000f) {
      if (f[0] <= 2523.599976f) {
        if (f[0] <= 2519.000000f) {
          if (f[4] <= 177.255005f) {
            return 0;
          } else {
            if (f[0] <= 2496.849976f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 40.949999f) {
            return 0;
          } else {
            return 2;
          }
        }
      } else {
        if (f[1] <= 0.133500f) {
          return 1;
        } else {
          if (f[4] <= 165.235001f) {
            if (f[4] <= 135.889999f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1285.549988f) {
        if (f[0] <= 2546.500000f) {
          if (f[0] <= 2543.750000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.263500f) {
            if (f[1] <= 0.255000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[2] <= 1280.950012f) {
              return 0;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[5] <= 39.200001f) {
          if (f[2] <= 1294.000000f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.906500f) {
            if (f[4] <= 252.764999f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 52.150000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      }
    }
  } else {
    if (f[5] <= 59.650000f) {
      return 2;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_32(const float *f) {
  if (f[1] <= 0.276500f) {
    if (f[2] <= 1261.599976f) {
      if (f[5] <= 45.049999f) {
        if (f[5] <= 41.000000f) {
          return 0;
        } else {
          if (f[1] <= -0.007000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[5] <= 58.800001f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[4] <= 167.115005f) {
        if (f[5] <= 42.600000f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 59.400000f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 250.080002f) {
      if (f[5] <= 62.800001f) {
        if (f[5] <= 39.200001f) {
          if (f[4] <= 158.635002f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 41.450001f) {
            return 1;
          } else {
            if (f[1] <= 0.956000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 53.650000f) {
        return 1;
      } else {
        if (f[5] <= 56.449999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_33(const float *f) {
  if (f[0] <= 2550.400024f) {
    if (f[4] <= 173.305000f) {
      if (f[0] <= 2532.549927f) {
        return 0;
      } else {
        if (f[0] <= 2548.750000f) {
          if (f[3] <= 11769.000000f) {
            if (f[1] <= 0.224000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      }
    } else {
      if (f[0] <= 2521.849976f) {
        if (f[5] <= 54.800001f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        if (f[2] <= 1266.449951f) {
          if (f[5] <= 53.650002f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[1] <= 0.906500f) {
      if (f[2] <= 1320.349976f) {
        if (f[4] <= 136.050003f) {
          if (f[3] <= 12247.500000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[0] <= 2572.050049f) {
            if (f[1] <= 0.378000f) {
              return 1;
            } else {
              return 0;
            }
          } else {
            if (f[0] <= 2622.850098f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[3] <= 13454.500000f) {
          if (f[4] <= 258.279991f) {
            if (f[5] <= 59.600000f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 50.900000f) {
        return 1;
      } else {
        if (f[2] <= 1345.599976f) {
          if (f[1] <= 0.965500f) {
            if (f[3] <= 12080.000000f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_34(const float *f) {
  if (f[4] <= 258.279991f) {
    if (f[0] <= 2550.400024f) {
      if (f[1] <= 0.127500f) {
        if (f[1] <= 0.102000f) {
          if (f[4] <= 193.979996f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[2] <= 1260.400024f) {
            if (f[2] <= 1259.950012f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[5] <= 43.050001f) {
          if (f[5] <= 39.400000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 46.100000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[0] <= 2691.150024f) {
        if (f[4] <= 127.270000f) {
          return 0;
        } else {
          if (f[0] <= 2644.599976f) {
            if (f[4] <= 150.605003f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 58.549999f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[5] <= 52.700001f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_35(const float *f) {
  if (f[1] <= 0.228000f) {
    if (f[5] <= 44.500000f) {
      if (f[5] <= 42.049999f) {
        if (f[4] <= 173.065002f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        return 0;
      }
    } else {
      if (f[1] <= 0.127500f) {
        if (f[5] <= 54.850000f) {
          return 1;
        } else {
          if (f[5] <= 59.700001f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[0] <= 2531.349976f) {
          if (f[1] <= 0.141000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[4] <= 249.610001f) {
      if (f[5] <= 39.200001f) {
        if (f[2] <= 1291.300049f) {
          if (f[3] <= 4812.500000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 60.750000f) {
          if (f[4] <= 123.530003f) {
            return 0;
          } else {
            if (f[5] <= 40.500000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[0] <= 2639.150024f) {
        return 2;
      } else {
        if (f[4] <= 258.279991f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_36(const float *f) {
  if (f[0] <= 2551.500000f) {
    if (f[5] <= 43.300001f) {
      if (f[5] <= 41.000000f) {
        return 0;
      } else {
        if (f[3] <= 13052.000000f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 56.150000f) {
        if (f[2] <= 1262.950012f) {
          if (f[4] <= 211.664993f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[0] <= 2539.000000f) {
            if (f[4] <= 195.445000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 60.250000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[1] <= 0.906500f) {
      if (f[1] <= 0.645000f) {
        if (f[5] <= 39.350000f) {
          if (f[1] <= 0.317500f) {
            return 0;
          } else {
            if (f[2] <= 1291.300049f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 41.400000f) {
            return 1;
          } else {
            if (f[5] <= 58.049999f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[0] <= 2625.599976f) {
          if (f[4] <= 227.669998f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[0] <= 2653.199951f) {
            if (f[5] <= 59.049999f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            if (f[5] <= 58.400000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 233.369995f) {
        return 1;
      } else {
        if (f[2] <= 1344.000000f) {
          if (f[5] <= 61.900000f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_37(const float *f) {
  if (f[4] <= 245.879997f) {
    if (f[1] <= 0.278500f) {
      if (f[4] <= 176.605003f) {
        if (f[4] <= 137.534996f) {
          return 0;
        } else {
          if (f[2] <= 1266.150024f) {
            return 0;
          } else {
            if (f[1] <= 0.236000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[5] <= 55.250000f) {
          if (f[3] <= 4891.000000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[4] <= 145.125000f) {
        if (f[0] <= 2575.899902f) {
          if (f[5] <= 41.350000f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[2] <= 1295.599976f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1345.599976f) {
          if (f[5] <= 62.800001f) {
            if (f[5] <= 40.450001f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 52.700001f) {
      return 1;
    } else {
      if (f[4] <= 256.294991f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_38(const float *f) {
  if (f[5] <= 57.549999f) {
    if (f[0] <= 2550.400024f) {
      if (f[5] <= 43.300001f) {
        if (f[4] <= 191.839996f) {
          if (f[0] <= 2541.000000f) {
            return 0;
          } else {
            if (f[0] <= 2541.900024f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 0.120500f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 39.150000f) {
        if (f[1] <= 0.331500f) {
          return 0;
        } else {
          if (f[5] <= 37.000000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[4] <= 284.864990f) {
          if (f[5] <= 40.450001f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 59.699999f) {
      if (f[4] <= 251.179993f) {
        if (f[0] <= 2580.000000f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      if (f[4] <= 203.285004f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_39(const float *f) {
  if (f[5] <= 57.549999f) {
    if (f[1] <= 0.278500f) {
      if (f[1] <= 0.184500f) {
        if (f[1] <= 0.129500f) {
          if (f[1] <= -0.024500f) {
            if (f[5] <= 39.900000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 44.400000f) {
              return 0;
            } else {
              return 1;
            }
          }
        } else {
          if (f[3] <= 14547.500000f) {
            if (f[3] <= 11152.000000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 42.750000f) {
          if (f[5] <= 39.299999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 46.250000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1347.700012f) {
        if (f[4] <= 124.170002f) {
          if (f[2] <= 1282.300049f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[0] <= 2663.099976f) {
            if (f[5] <= 39.200001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 49.150000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1271.849976f) {
      return 2;
    } else {
      if (f[0] <= 2604.000000f) {
        return 1;
      } else {
        if (f[4] <= 201.195000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_40(const float *f) {
  if (f[4] <= 240.254997f) {
    if (f[1] <= 0.255500f) {
      if (f[5] <= 42.650000f) {
        if (f[5] <= 39.450001f) {
          return 0;
        } else {
          if (f[2] <= 1267.150024f) {
            if (f[3] <= 13694.000000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[1] <= 0.081000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1286.049988f) {
        if (f[4] <= 143.419998f) {
          if (f[1] <= 0.352000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 40.600000f) {
            return 0;
          } else {
            if (f[3] <= 4764.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[2] <= 1322.250000f) {
          if (f[2] <= 1290.850037f) {
            if (f[2] <= 1289.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[3] <= 14088.500000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[2] <= 1324.900024f) {
            return 2;
          } else {
            if (f[4] <= 189.065002f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    }
  } else {
    if (f[2] <= 1267.699951f) {
      return 2;
    } else {
      if (f[2] <= 1308.550049f) {
        return 1;
      } else {
        if (f[1] <= 0.899000f) {
          if (f[5] <= 52.550001f) {
            return 1;
          } else {
            if (f[0] <= 2656.400024f) {
              return 2;
            } else {
              return 2;
            }
          }
        } else {
          if (f[5] <= 57.500000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_41(const float *f) {
  if (f[4] <= 256.239990f) {
    if (f[2] <= 1275.949951f) {
      if (f[5] <= 42.750000f) {
        if (f[4] <= 174.889999f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= 0.110500f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 39.200001f) {
        if (f[4] <= 144.250000f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 1.118500f) {
          if (f[0] <= 2656.799927f) {
            if (f[5] <= 59.199999f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            if (f[1] <= 0.863500f) {
              return 2;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 53.650000f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_42(const float *f) {
  if (f[0] <= 2538.750000f) {
    if (f[4] <= 228.075005f) {
      if (f[4] <= 173.980003f) {
        if (f[5] <= 42.049999f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[3] <= 9897.000000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[1] <= 0.124500f) {
        if (f[5] <= 58.400000f) {
          return 2;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1328.400024f) {
      if (f[5] <= 40.750000f) {
        if (f[1] <= 0.451000f) {
          if (f[4] <= 156.945000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 270.850006f) {
          if (f[5] <= 61.400000f) {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 52.650000f) {
        return 1;
      } else {
        if (f[1] <= 0.919500f) {
          if (f[2] <= 1332.299988f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_43(const float *f) {
  if (f[5] <= 57.650000f) {
    if (f[4] <= 161.480003f) {
      if (f[2] <= 1282.600037f) {
        if (f[1] <= 0.327000f) {
          if (f[5] <= 41.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 122.245003f) {
          return 0;
        } else {
          if (f[0] <= 2580.850098f) {
            if (f[5] <= 46.950001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[4] <= 284.864990f) {
        if (f[2] <= 1266.399963f) {
          if (f[3] <= 13134.500000f) {
            if (f[4] <= 178.840004f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 174.400002f) {
              return 0;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 0.881500f) {
            if (f[2] <= 1275.750000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.912000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 188.645004f) {
      return 1;
    } else {
      if (f[5] <= 58.950001f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_44(const float *f) {
  if (f[5] <= 40.850000f) {
    if (f[4] <= 193.979996f) {
      if (f[1] <= 0.462000f) {
        return 0;
      } else {
        return 1;
      }
    } else {
      return 1;
    }
  } else {
    if (f[5] <= 58.950001f) {
      if (f[0] <= 2722.449951f) {
        if (f[4] <= 273.079987f) {
          if (f[4] <= 123.895000f) {
            if (f[3] <= 11655.500000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[0] <= 2523.250000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 59.500000f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_45(const float *f) {
  if (f[1] <= 0.282500f) {
    if (f[5] <= 44.100000f) {
      if (f[5] <= 42.350000f) {
        if (f[4] <= 176.264999f) {
          if (f[4] <= 167.150002f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        return 0;
      }
    } else {
      if (f[1] <= 0.126500f) {
        if (f[5] <= 54.800001f) {
          return 1;
        } else {
          if (f[5] <= 59.700001f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 58.250000f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 250.080002f) {
      if (f[0] <= 2721.899902f) {
        if (f[5] <= 39.200001f) {
          if (f[1] <= 0.446500f) {
            if (f[1] <= 0.304000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 64.100002f) {
            if (f[5] <= 41.700001f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 53.050001f) {
        return 1;
      } else {
        if (f[0] <= 2670.099976f) {
          if (f[2] <= 1332.299988f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_46(const float *f) {
  if (f[5] <= 42.400000f) {
    if (f[1] <= 0.507500f) {
      if (f[2] <= 1273.350037f) {
        if (f[4] <= 191.839996f) {
          if (f[2] <= 1268.050049f) {
            return 0;
          } else {
            if (f[2] <= 1268.700012f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 153.989998f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      return 1;
    }
  } else {
    if (f[0] <= 2523.299927f) {
      if (f[1] <= 0.107500f) {
        if (f[4] <= 225.309998f) {
          return 1;
        } else {
          if (f[0] <= 2509.250000f) {
            return 2;
          } else {
            if (f[4] <= 328.285004f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 56.549999f) {
        if (f[2] <= 1338.349976f) {
          if (f[4] <= 259.199989f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      } else {
        if (f[2] <= 1314.750000f) {
          if (f[4] <= 225.389999f) {
            if (f[5] <= 58.099998f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          if (f[3] <= 13123.500000f) {
            return 2;
          } else {
            if (f[4] <= 255.370003f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_47(const float *f) {
  if (f[0] <= 2551.150024f) {
    if (f[0] <= 2519.299927f) {
      if (f[0] <= 2510.449951f) {
        if (f[2] <= 1241.299988f) {
          if (f[0] <= 2480.099976f) {
            if (f[2] <= 1234.799988f) {
              return 0;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          if (f[4] <= 211.309998f) {
            if (f[5] <= 42.049999f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 41.000000f) {
          return 0;
        } else {
          if (f[3] <= 12757.000000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[1] <= 0.146000f) {
        if (f[5] <= 45.250000f) {
          if (f[4] <= 156.925003f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[2] <= 1262.250000f) {
            if (f[5] <= 58.950001f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 42.750000f) {
          if (f[5] <= 40.450001f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 53.350000f) {
            if (f[2] <= 1269.500000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      }
    }
  } else {
    if (f[4] <= 250.080002f) {
      if (f[2] <= 1360.849976f) {
        if (f[1] <= 0.781500f) {
          if (f[4] <= 140.080002f) {
            if (f[0] <= 2569.799927f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 38.450001f) {
              return 0;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 58.549999f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 52.700001f) {
        return 1;
      } else {
        if (f[5] <= 56.449999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_48(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[5] <= 42.350000f) {
      if (f[0] <= 2593.500000f) {
        if (f[5] <= 40.750000f) {
          if (f[4] <= 173.065002f) {
            if (f[4] <= 167.150002f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.261000f) {
            if (f[4] <= 128.025002f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[3] <= 9597.000000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[1] <= 1.192500f) {
        if (f[4] <= 266.854996f) {
          if (f[0] <= 2521.949951f) {
            return 1;
          } else {
            if (f[5] <= 42.549999f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[5] <= 59.650000f) {
      return 2;
    } else {
      if (f[4] <= 193.895004f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_49(const float *f) {
  if (f[5] <= 57.949999f) {
    if (f[0] <= 2551.500000f) {
      if (f[0] <= 2519.900024f) {
        if (f[4] <= 175.880005f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[3] <= 11516.500000f) {
          if (f[4] <= 165.235001f) {
            if (f[5] <= 40.600000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.144500f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[0] <= 2530.250000f) {
            if (f[3] <= 14765.500000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.220000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      }
    } else {
      if (f[4] <= 122.245003f) {
        if (f[5] <= 34.699999f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 284.864990f) {
          if (f[4] <= 145.125000f) {
            if (f[2] <= 1285.549988f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 38.600000f) {
              return 0;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 189.615005f) {
      return 1;
    } else {
      if (f[3] <= 4783.500000f) {
        if (f[4] <= 257.565010f) {
          return 2;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_50(const float *f) {
  if (f[4] <= 256.239990f) {
    if (f[0] <= 2551.699951f) {
      if (f[5] <= 42.750000f) {
        if (f[0] <= 2536.050049f) {
          if (f[5] <= 40.900000f) {
            return 0;
          } else {
            if (f[2] <= 1255.949951f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 39.400000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1259.750000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[2] <= 1361.000000f) {
        if (f[4] <= 121.360001f) {
          return 0;
        } else {
          if (f[0] <= 2579.850098f) {
            if (f[4] <= 155.815002f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 60.449999f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[5] <= 52.700001f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_51(const float *f) {
  if (f[5] <= 42.750000f) {
    if (f[1] <= 0.507500f) {
      if (f[4] <= 191.839996f) {
        if (f[5] <= 40.950001f) {
          return 0;
        } else {
          if (f[2] <= 1267.150024f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 1;
      }
    } else {
      return 1;
    }
  } else {
    if (f[4] <= 242.644997f) {
      if (f[0] <= 2687.500000f) {
        if (f[0] <= 2520.449951f) {
          if (f[0] <= 2502.200073f) {
            return 1;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 62.800001f) {
            if (f[1] <= 0.387500f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[1] <= 0.227000f) {
        return 2;
      } else {
        if (f[4] <= 282.614990f) {
          if (f[3] <= 11323.500000f) {
            if (f[1] <= 0.921000f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            if (f[0] <= 2671.400024f) {
              return 1;
            } else {
              return 2;
            }
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_52(const float *f) {
  if (f[0] <= 2551.699951f) {
    if (f[5] <= 44.100000f) {
      if (f[5] <= 41.000000f) {
        if (f[5] <= 40.250000f) {
          if (f[2] <= 1270.500000f) {
            return 0;
          } else {
            if (f[5] <= 38.100000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[2] <= 1257.250000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[1] <= 0.115500f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      if (f[4] <= 232.790001f) {
        if (f[1] <= 0.110000f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        if (f[2] <= 1263.000000f) {
          if (f[5] <= 57.850000f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 58.199999f) {
      if (f[1] <= 0.961000f) {
        if (f[4] <= 145.125000f) {
          if (f[0] <= 2583.900024f) {
            if (f[5] <= 44.550001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[2] <= 1303.700012f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[2] <= 1331.549988f) {
            if (f[0] <= 2579.850098f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[3] <= 10169.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[0] <= 2713.099976f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 59.699999f) {
        return 2;
      } else {
        if (f[0] <= 2634.400024f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_53(const float *f) {
  if (f[5] <= 41.900000f) {
    if (f[5] <= 40.250000f) {
      if (f[1] <= 0.475500f) {
        if (f[4] <= 167.150002f) {
          return 0;
        } else {
          if (f[3] <= 11105.500000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 1;
      }
    } else {
      if (f[4] <= 148.504997f) {
        return 0;
      } else {
        return 1;
      }
    }
  } else {
    if (f[4] <= 253.445000f) {
      if (f[1] <= 1.077500f) {
        if (f[5] <= 59.049999f) {
          if (f[2] <= 1260.250000f) {
            if (f[0] <= 2501.300049f) {
              return 1;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 57.400000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[2] <= 1322.500000f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 54.050001f) {
        return 1;
      } else {
        if (f[4] <= 260.200012f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_54(const float *f) {
  if (f[2] <= 1270.400024f) {
    if (f[5] <= 45.900000f) {
      if (f[4] <= 169.395004f) {
        return 0;
      } else {
        return 0;
      }
    } else {
      if (f[5] <= 53.650002f) {
        return 1;
      } else {
        if (f[0] <= 2523.850098f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 249.734993f) {
      if (f[5] <= 39.400000f) {
        if (f[0] <= 2584.450073f) {
          if (f[3] <= 5106.500000f) {
            if (f[4] <= 123.125000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        if (f[0] <= 2721.899902f) {
          if (f[1] <= 0.780500f) {
            if (f[0] <= 2550.150024f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 58.700001f) {
              return 1;
            } else {
              return 2;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[1] <= 0.899000f) {
        if (f[3] <= 4924.000000f) {
          return 1;
        } else {
          if (f[4] <= 285.690002f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[2] <= 1344.000000f) {
          if (f[4] <= 316.599991f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_55(const float *f) {
  if (f[5] <= 41.900000f) {
    if (f[5] <= 40.150000f) {
      if (f[2] <= 1294.000000f) {
        if (f[5] <= 39.450001f) {
          if (f[1] <= 0.292500f) {
            return 0;
          } else {
            if (f[0] <= 2558.750000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[0] <= 2518.899902f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 0;
      }
    } else {
      if (f[1] <= 0.334500f) {
        if (f[4] <= 141.790001f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        return 1;
      }
    }
  } else {
    if (f[4] <= 250.174995f) {
      if (f[0] <= 2721.899902f) {
        if (f[2] <= 1253.949951f) {
          return 2;
        } else {
          if (f[2] <= 1322.250000f) {
            if (f[4] <= 123.895000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 60.500000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[4] <= 282.904999f) {
        if (f[5] <= 56.699999f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_56(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[5] <= 42.049999f) {
      if (f[2] <= 1295.750000f) {
        if (f[4] <= 193.979996f) {
          if (f[4] <= 172.084999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        return 1;
      }
    } else {
      if (f[5] <= 60.750000f) {
        if (f[0] <= 2519.550049f) {
          return 1;
        } else {
          if (f[4] <= 125.395000f) {
            return 0;
          } else {
            if (f[1] <= 0.175000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[0] <= 2535.349976f) {
      return 2;
    } else {
      if (f[1] <= 0.820500f) {
        if (f[3] <= 11194.500000f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_57(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[5] <= 43.150002f) {
      if (f[1] <= -0.155000f) {
        return 0;
      } else {
        if (f[2] <= 1261.000000f) {
          return 0;
        } else {
          if (f[4] <= 164.790001f) {
            if (f[0] <= 2536.500000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      }
    } else {
      if (f[5] <= 53.650002f) {
        return 1;
      } else {
        if (f[5] <= 58.450001f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 57.100000f) {
      if (f[0] <= 2567.599976f) {
        if (f[4] <= 142.754997f) {
          if (f[0] <= 2562.450073f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 163.959999f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1338.849976f) {
          if (f[4] <= 143.544998f) {
            if (f[2] <= 1306.400024f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 39.100000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 1.056500f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[4] <= 170.560005f) {
        return 1;
      } else {
        if (f[5] <= 58.199999f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_58(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[5] <= 42.450001f) {
      if (f[4] <= 184.110001f) {
        if (f[5] <= 39.400000f) {
          if (f[2] <= 1289.150024f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[0] <= 2560.500000f) {
            if (f[4] <= 159.050003f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[0] <= 2559.500000f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 62.950001f) {
        if (f[5] <= 43.250000f) {
          if (f[2] <= 1292.099976f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.105500f) {
            return 1;
          } else {
            if (f[0] <= 2676.850098f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[5] <= 54.200001f) {
      return 2;
    } else {
      if (f[5] <= 56.449999f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_59(const float *f) {
  if (f[1] <= 0.263000f) {
    if (f[0] <= 2519.400024f) {
      if (f[3] <= 9787.500000f) {
        if (f[4] <= 227.355003f) {
          if (f[1] <= -0.070500f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 2;
        }
      } else {
        if (f[1] <= -0.017000f) {
          if (f[5] <= 52.250000f) {
            if (f[0] <= 2476.500000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 2;
          }
        } else {
          if (f[1] <= 0.067500f) {
            if (f[1] <= -0.003000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 47.949999f) {
              return 0;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[0] <= 2538.750000f) {
        if (f[4] <= 172.500000f) {
          if (f[5] <= 42.049999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 266.954994f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 46.000000f) {
          if (f[3] <= 11133.000000f) {
            return 0;
          } else {
            if (f[5] <= 39.150000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[4] <= 257.885002f) {
      if (f[0] <= 2721.899902f) {
        if (f[1] <= 0.781500f) {
          if (f[1] <= 0.431500f) {
            if (f[5] <= 40.250000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[2] <= 1294.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 0.799000f) {
            return 2;
          } else {
            if (f[2] <= 1335.250000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1312.599976f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_60(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[2] <= 1276.149963f) {
      if (f[0] <= 2523.500000f) {
        if (f[1] <= -0.155000f) {
          return 0;
        } else {
          if (f[3] <= 13235.000000f) {
            if (f[5] <= 41.000000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[3] <= 13320.000000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[5] <= 43.050001f) {
          if (f[5] <= 39.400000f) {
            return 0;
          } else {
            if (f[0] <= 2545.150024f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[3] <= 13785.500000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[0] <= 2706.900024f) {
        if (f[4] <= 147.685005f) {
          if (f[2] <= 1307.549988f) {
            if (f[5] <= 42.400002f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[2] <= 1322.250000f) {
            if (f[5] <= 39.200001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[3] <= 11695.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1266.849976f) {
      return 2;
    } else {
      if (f[0] <= 2623.000000f) {
        return 1;
      } else {
        if (f[0] <= 2689.550049f) {
          if (f[4] <= 282.614990f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_61(const float *f) {
  if (f[5] <= 42.049999f) {
    if (f[4] <= 176.049995f) {
      if (f[1] <= 0.446500f) {
        if (f[5] <= 40.750000f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        return 0;
      }
    } else {
      if (f[5] <= 39.650000f) {
        return 1;
      } else {
        return 1;
      }
    }
  } else {
    if (f[4] <= 250.080002f) {
      if (f[5] <= 60.650002f) {
        if (f[2] <= 1261.000000f) {
          if (f[4] <= 187.279999f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2550.150024f) {
            if (f[3] <= 12412.500000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[2] <= 1338.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1269.049988f) {
        return 2;
      } else {
        if (f[1] <= 0.881500f) {
          if (f[5] <= 54.800001f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_62(const float *f) {
  if (f[5] <= 42.750000f) {
    if (f[4] <= 192.149994f) {
      if (f[5] <= 42.049999f) {
        if (f[2] <= 1291.300049f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        return 0;
      }
    } else {
      return 1;
    }
  } else {
    if (f[5] <= 59.049999f) {
      if (f[4] <= 285.154999f) {
        if (f[4] <= 133.180000f) {
          return 1;
        } else {
          if (f[4] <= 255.079994f) {
            if (f[5] <= 55.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[1] <= 0.236000f) {
        return 2;
      } else {
        if (f[4] <= 197.020004f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_63(const float *f) {
  if (f[2] <= 1275.650024f) {
    if (f[0] <= 2520.599976f) {
      if (f[4] <= 219.385002f) {
        if (f[4] <= 177.255005f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1267.900024f) {
        if (f[3] <= 14739.500000f) {
          if (f[5] <= 42.950001f) {
            return 0;
          } else {
            if (f[4] <= 291.849998f) {
              return 1;
            } else {
              return 2;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[2] <= 1273.250000f) {
          if (f[5] <= 41.900000f) {
            return 0;
          } else {
            if (f[4] <= 188.099998f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[3] <= 10385.500000f) {
            return 0;
          } else {
            if (f[0] <= 2548.349976f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      }
    }
  } else {
    if (f[4] <= 263.309998f) {
      if (f[5] <= 39.200001f) {
        if (f[4] <= 146.270004f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 60.350000f) {
          if (f[5] <= 57.549999f) {
            if (f[2] <= 1280.599976f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 201.205002f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[5] <= 55.549999f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_64(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[0] <= 2516.400024f) {
      if (f[0] <= 2477.000000f) {
        if (f[4] <= 202.055000f) {
          return 0;
        } else {
          return 2;
        }
      } else {
        if (f[0] <= 2481.949951f) {
          if (f[4] <= 289.524994f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          if (f[0] <= 2485.500000f) {
            return 0;
          } else {
            if (f[4] <= 178.380005f) {
              return 0;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 167.150002f) {
        if (f[5] <= 42.950001f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 58.750000f) {
          if (f[5] <= 41.850000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 57.549999f) {
      if (f[2] <= 1338.849976f) {
        if (f[5] <= 39.150000f) {
          if (f[2] <= 1292.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.881500f) {
            if (f[0] <= 2561.000000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[1] <= 0.562000f) {
        return 1;
      } else {
        if (f[5] <= 58.900000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_65(const float *f) {
  if (f[0] <= 2552.299927f) {
    if (f[0] <= 2520.400024f) {
      if (f[4] <= 223.739998f) {
        if (f[4] <= 176.330002f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1267.550049f) {
        if (f[3] <= 14636.000000f) {
          if (f[4] <= 185.934998f) {
            return 0;
          } else {
            return 2;
          }
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 42.750000f) {
          if (f[4] <= 136.024994f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[0] <= 2539.000000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    }
  } else {
    if (f[5] <= 59.500000f) {
      if (f[4] <= 276.029999f) {
        if (f[4] <= 123.475002f) {
          if (f[5] <= 38.350000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 36.799999f) {
            if (f[1] <= 0.385500f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 40.450001f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_66(const float *f) {
  if (f[1] <= 0.264500f) {
    if (f[4] <= 249.270004f) {
      if (f[4] <= 173.980003f) {
        if (f[1] <= 0.176500f) {
          return 0;
        } else {
          if (f[0] <= 2537.650024f) {
            if (f[1] <= 0.195000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[4] <= 155.044998f) {
              return 0;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[2] <= 1271.349976f) {
          if (f[0] <= 2507.849976f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      }
    } else {
      return 2;
    }
  } else {
    if (f[0] <= 2667.599976f) {
      if (f[4] <= 150.605003f) {
        if (f[0] <= 2574.450073f) {
          if (f[5] <= 41.350000f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 39.900002f) {
            return 0;
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 58.950001f) {
          if (f[5] <= 39.000000f) {
            return 0;
          } else {
            if (f[1] <= 0.875000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 0.700000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[4] <= 256.239990f) {
        if (f[2] <= 1345.599976f) {
          if (f[0] <= 2674.649902f) {
            return 2;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_67(const float *f) {
  if (f[5] <= 42.049999f) {
    if (f[4] <= 196.705002f) {
      if (f[0] <= 2562.599976f) {
        if (f[4] <= 167.099998f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[0] <= 2568.150024f) {
          return 0;
        } else {
          if (f[3] <= 11040.000000f) {
            return 0;
          } else {
            return 0;
          }
        }
      }
    } else {
      return 1;
    }
  } else {
    if (f[4] <= 250.080002f) {
      if (f[4] <= 133.425003f) {
        return 0;
      } else {
        if (f[5] <= 59.049999f) {
          if (f[2] <= 1260.900024f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 193.895004f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[5] <= 53.850000f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_68(const float *f) {
  if (f[1] <= 0.276500f) {
    if (f[2] <= 1258.250000f) {
      if (f[4] <= 223.739998f) {
        if (f[1] <= -0.152500f) {
          return 0;
        } else {
          if (f[5] <= 42.199999f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 40.250000f) {
        return 0;
      } else {
        if (f[5] <= 53.800001f) {
          if (f[5] <= 44.100000f) {
            if (f[4] <= 143.430000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.147500f) {
            return 2;
          } else {
            return 1;
          }
        }
      }
    }
  } else {
    if (f[5] <= 58.199999f) {
      if (f[2] <= 1361.250000f) {
        if (f[5] <= 39.200001f) {
          if (f[2] <= 1289.150024f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 258.489990f) {
            if (f[4] <= 141.514999f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1306.750000f) {
        return 1;
      } else {
        if (f[2] <= 1314.750000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_69(const float *f) {
  if (f[4] <= 258.050003f) {
    if (f[4] <= 162.925003f) {
      if (f[1] <= 0.346000f) {
        if (f[1] <= 0.175000f) {
          return 0;
        } else {
          if (f[4] <= 143.970001f) {
            if (f[5] <= 40.000000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[0] <= 2588.800049f) {
          if (f[3] <= 12422.500000f) {
            if (f[5] <= 39.900002f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[4] <= 138.150002f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[0] <= 2704.800049f) {
        if (f[4] <= 169.404999f) {
          if (f[5] <= 38.350000f) {
            return 0;
          } else {
            if (f[1] <= 0.283500f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[4] <= 233.040001f) {
            if (f[2] <= 1322.050049f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[3] <= 11270.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1267.699951f) {
      return 2;
    } else {
      if (f[2] <= 1314.049988f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_70(const float *f) {
  if (f[0] <= 2551.500000f) {
    if (f[2] <= 1258.900024f) {
      if (f[4] <= 178.380005f) {
        return 0;
      } else {
        if (f[2] <= 1238.250000f) {
          return 2;
        } else {
          if (f[1] <= 0.086500f) {
            if (f[5] <= 59.350000f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[4] <= 165.235001f) {
        if (f[5] <= 42.050001f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 268.444992f) {
          if (f[5] <= 41.949999f) {
            return 1;
          } else {
            if (f[3] <= 14169.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 58.199999f) {
      if (f[1] <= 1.152000f) {
        if (f[2] <= 1286.900024f) {
          if (f[5] <= 42.250000f) {
            if (f[3] <= 11783.000000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[2] <= 1285.349976f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[2] <= 1331.549988f) {
            if (f[4] <= 134.360001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 53.450001f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1314.750000f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_71(const float *f) {
  if (f[0] <= 2548.400024f) {
    if (f[4] <= 176.605003f) {
      if (f[4] <= 167.150002f) {
        if (f[2] <= 1266.250000f) {
          return 0;
        } else {
          if (f[3] <= 11835.000000f) {
            if (f[3] <= 10579.000000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 0;
          }
        }
      } else {
        return 0;
      }
    } else {
      if (f[4] <= 282.324997f) {
        if (f[5] <= 55.250000f) {
          if (f[1] <= 0.074000f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1330.700012f) {
      if (f[4] <= 134.705002f) {
        if (f[2] <= 1284.700012f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= 0.664000f) {
          if (f[4] <= 145.125000f) {
            if (f[0] <= 2587.800049f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2578.900024f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[4] <= 233.284996f) {
            if (f[0] <= 2644.199951f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 276.819992f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 171.785004f) {
        return 1;
      } else {
        if (f[4] <= 254.540001f) {
          if (f[2] <= 1345.000000f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_72(const float *f) {
  if (f[1] <= 0.209000f) {
    if (f[5] <= 44.500000f) {
      if (f[5] <= 41.000000f) {
        return 0;
      } else {
        return 0;
      }
    } else {
      if (f[5] <= 58.800001f) {
        if (f[1] <= 0.133500f) {
          if (f[4] <= 216.039993f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[1] <= 0.906000f) {
      if (f[4] <= 136.050003f) {
        if (f[1] <= 0.371500f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 263.344986f) {
          if (f[0] <= 2644.599976f) {
            if (f[0] <= 2578.700073f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 60.400000f) {
              return 1;
            } else {
              return 2;
            }
          }
        } else {
          if (f[5] <= 60.550001f) {
            return 1;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[1] <= 1.014500f) {
        if (f[5] <= 53.150000f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        if (f[1] <= 1.199500f) {
          if (f[0] <= 2717.000000f) {
            if (f[3] <= 10198.500000f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_73(const float *f) {
  if (f[0] <= 2550.950073f) {
    if (f[4] <= 173.980003f) {
      if (f[0] <= 2544.750000f) {
        if (f[0] <= 2532.650024f) {
          return 0;
        } else {
          if (f[1] <= 0.182000f) {
            return 0;
          } else {
            if (f[5] <= 39.400000f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[4] <= 135.635002f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      if (f[1] <= 0.111500f) {
        if (f[5] <= 55.350000f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        if (f[2] <= 1264.250000f) {
          if (f[4] <= 292.229996f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[4] <= 253.855003f) {
      if (f[4] <= 147.685005f) {
        if (f[4] <= 121.610001f) {
          return 0;
        } else {
          if (f[2] <= 1290.350037f) {
            if (f[3] <= 10951.000000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1322.250000f) {
          if (f[1] <= 0.431500f) {
            if (f[4] <= 153.989998f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 1.039500f) {
            if (f[4] <= 185.520004f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[1] <= 0.808500f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_74(const float *f) {
  if (f[2] <= 1274.350037f) {
    if (f[5] <= 53.650002f) {
      if (f[0] <= 2534.800049f) {
        if (f[1] <= -0.128500f) {
          if (f[1] <= -0.161500f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 175.190002f) {
            if (f[2] <= 1266.250000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1273.250000f) {
          if (f[2] <= 1271.900024f) {
            if (f[5] <= 41.099998f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.253500f) {
            return 0;
          } else {
            return 0;
          }
        }
      }
    } else {
      if (f[4] <= 271.115005f) {
        return 2;
      } else {
        return 2;
      }
    }
  } else {
    if (f[0] <= 2661.600098f) {
      if (f[5] <= 38.450001f) {
        if (f[4] <= 156.985001f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= 0.675000f) {
          if (f[5] <= 40.600000f) {
            return 0;
          } else {
            if (f[0] <= 2620.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[3] <= 11986.500000f) {
            if (f[0] <= 2657.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 59.000000f) {
              return 1;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 232.969994f) {
        if (f[0] <= 2711.450073f) {
          if (f[2] <= 1339.650024f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        if (f[5] <= 54.650000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_75(const float *f) {
  if (f[1] <= 0.277500f) {
    if (f[4] <= 176.605003f) {
      if (f[4] <= 167.115005f) {
        if (f[5] <= 42.600000f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        return 0;
      }
    } else {
      if (f[0] <= 2526.849976f) {
        if (f[4] <= 227.330002f) {
          if (f[2] <= 1256.849976f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2523.750000f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[0] <= 2531.349976f) {
          return 1;
        } else {
          return 1;
        }
      }
    }
  } else {
    if (f[0] <= 2667.900024f) {
      if (f[1] <= 0.481000f) {
        if (f[4] <= 145.125000f) {
          if (f[4] <= 121.610001f) {
            return 0;
          } else {
            if (f[5] <= 44.500000f) {
              return 0;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 41.850000f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[4] <= 282.614990f) {
          if (f[5] <= 60.500000f) {
            if (f[5] <= 39.850000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 51.650000f) {
        return 1;
      } else {
        if (f[4] <= 254.540001f) {
          if (f[0] <= 2691.150024f) {
            return 2;
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_76(const float *f) {
  if (f[0] <= 2556.949951f) {
    if (f[5] <= 44.100000f) {
      if (f[4] <= 196.705002f) {
        if (f[0] <= 2536.500000f) {
          return 0;
        } else {
          if (f[1] <= 0.204500f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        return 1;
      }
    } else {
      if (f[4] <= 276.940002f) {
        if (f[0] <= 2519.550049f) {
          if (f[5] <= 53.799999f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[4] <= 164.864998f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1262.049988f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[1] <= 0.881500f) {
      if (f[0] <= 2573.800049f) {
        if (f[5] <= 40.700001f) {
          return 0;
        } else {
          if (f[5] <= 55.900000f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[1] <= 0.649500f) {
          if (f[2] <= 1292.250000f) {
            if (f[5] <= 44.050001f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2606.000000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 0.855500f) {
            if (f[4] <= 238.669998f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[5] <= 52.600000f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_77(const float *f) {
  if (f[2] <= 1275.750000f) {
    if (f[4] <= 176.605003f) {
      if (f[4] <= 167.115005f) {
        return 0;
      } else {
        return 0;
      }
    } else {
      if (f[5] <= 53.800001f) {
        if (f[2] <= 1248.750000f) {
          return 1;
        } else {
          if (f[5] <= 44.500000f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[1] <= 0.134500f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[2] <= 1328.400024f) {
      if (f[0] <= 2581.850098f) {
        if (f[5] <= 39.350000f) {
          if (f[2] <= 1279.849976f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 56.700001f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1309.900024f) {
          if (f[5] <= 39.200001f) {
            return 0;
          } else {
            if (f[5] <= 57.350000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 62.500000f) {
            return 1;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[5] <= 56.549999f) {
        if (f[4] <= 246.300003f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 212.110001f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_78(const float *f) {
  if (f[4] <= 257.830002f) {
    if (f[2] <= 1275.650024f) {
      if (f[5] <= 44.100000f) {
        if (f[5] <= 41.000000f) {
          return 0;
        } else {
          if (f[0] <= 2521.349976f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1259.750000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[4] <= 141.514999f) {
        if (f[5] <= 44.550001f) {
          if (f[5] <= 38.850000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 60.849998f) {
          if (f[4] <= 154.154999f) {
            if (f[5] <= 44.600000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2571.300049f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[1] <= 0.788500f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  } else {
    if (f[4] <= 282.904999f) {
      if (f[1] <= 0.605000f) {
        return 1;
      } else {
        if (f[5] <= 67.750000f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_79(const float *f) {
  if (f[4] <= 242.644997f) {
    if (f[1] <= 0.276500f) {
      if (f[5] <= 44.000000f) {
        if (f[4] <= 173.065002f) {
          if (f[0] <= 2536.150024f) {
            return 0;
          } else {
            if (f[0] <= 2537.799927f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 228.075005f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 40.450001f) {
        if (f[3] <= 10221.500000f) {
          if (f[4] <= 140.080002f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2565.400024f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[0] <= 2713.550049f) {
          if (f[5] <= 62.800001f) {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[1] <= 0.191000f) {
      return 2;
    } else {
      if (f[4] <= 257.885002f) {
        if (f[5] <= 58.750000f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        if (f[2] <= 1324.799988f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_80(const float *f) {
  if (f[5] <= 40.950001f) {
    if (f[4] <= 190.709999f) {
      if (f[1] <= 0.462000f) {
        if (f[4] <= 167.150002f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        return 0;
      }
    } else {
      return 1;
    }
  } else {
    if (f[5] <= 57.549999f) {
      if (f[0] <= 2506.650024f) {
        if (f[0] <= 2498.699951f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[2] <= 1356.549988f) {
          if (f[4] <= 258.279991f) {
            if (f[0] <= 2547.000000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[3] <= 14268.000000f) {
        if (f[0] <= 2545.699951f) {
          return 2;
        } else {
          if (f[4] <= 201.195000f) {
            return 1;
          } else {
            return 2;
          }
        }
      } else {
        if (f[4] <= 303.000000f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_81(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[0] <= 2548.900024f) {
      if (f[1] <= 0.188000f) {
        if (f[4] <= 173.980003f) {
          return 0;
        } else {
          if (f[4] <= 220.719994f) {
            if (f[4] <= 192.149994f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[1] <= 0.196000f) {
          return 1;
        } else {
          if (f[4] <= 163.639999f) {
            if (f[4] <= 141.380005f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[4] <= 209.695000f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    } else {
      if (f[5] <= 38.650000f) {
        return 0;
      } else {
        if (f[1] <= 1.056500f) {
          if (f[4] <= 123.530003f) {
            return 1;
          } else {
            if (f[5] <= 57.549999f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 208.190002f) {
      return 2;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_82(const float *f) {
  if (f[5] <= 40.549999f) {
    if (f[0] <= 2591.450073f) {
      if (f[0] <= 2554.099976f) {
        if (f[4] <= 166.754997f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 160.104996f) {
          return 0;
        } else {
          return 1;
        }
      }
    } else {
      return 1;
    }
  } else {
    if (f[0] <= 2520.599976f) {
      if (f[5] <= 54.850000f) {
        if (f[5] <= 43.300001f) {
          if (f[4] <= 144.325005f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1333.950012f) {
        if (f[5] <= 58.950001f) {
          if (f[4] <= 116.910000f) {
            return 1;
          } else {
            if (f[2] <= 1266.549988f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 62.500000f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        if (f[0] <= 2692.349976f) {
          if (f[5] <= 58.799999f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[5] <= 54.400000f) {
            return 1;
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_83(const float *f) {
  if (f[0] <= 2556.699951f) {
    if (f[1] <= 0.112500f) {
      if (f[2] <= 1249.750000f) {
        if (f[5] <= 58.800001f) {
          if (f[4] <= 173.065002f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      } else {
        if (f[1] <= 0.046500f) {
          if (f[4] <= 196.555000f) {
            return 0;
          } else {
            return 2;
          }
        } else {
          if (f[4] <= 178.380005f) {
            return 0;
          } else {
            if (f[5] <= 61.700001f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[1] <= 0.188000f) {
        if (f[5] <= 40.400000f) {
          return 0;
        } else {
          if (f[0] <= 2523.799927f) {
            return 2;
          } else {
            if (f[3] <= 10550.000000f) {
              return 2;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[4] <= 156.230003f) {
          if (f[4] <= 136.389999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[4] <= 179.139999f) {
            return 1;
          } else {
            if (f[0] <= 2542.149902f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    }
  } else {
    if (f[0] <= 2653.199951f) {
      if (f[1] <= 0.385000f) {
        if (f[2] <= 1284.700012f) {
          if (f[1] <= 0.343500f) {
            if (f[4] <= 143.419998f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 167.579994f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 0;
        }
      } else {
        if (f[2] <= 1322.250000f) {
          if (f[5] <= 39.700001f) {
            return 0;
          } else {
            if (f[1] <= 0.663000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[0] <= 2646.800049f) {
            return 2;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[4] <= 196.959999f) {
        if (f[0] <= 2670.550049f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        if (f[4] <= 257.885002f) {
          if (f[0] <= 2704.800049f) {
            if (f[1] <= 0.874500f) {
              return 2;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_84(const float *f) {
  if (f[4] <= 253.445000f) {
    if (f[2] <= 1276.149963f) {
      if (f[4] <= 176.834999f) {
        if (f[0] <= 2532.650024f) {
          if (f[5] <= 41.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 41.900000f) {
            if (f[4] <= 152.649994f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1259.750000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[5] <= 62.950001f) {
        if (f[5] <= 39.200001f) {
          if (f[2] <= 1291.750000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 1.029500f) {
            if (f[4] <= 143.120003f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[2] <= 1267.699951f) {
      return 2;
    } else {
      if (f[0] <= 2666.849976f) {
        if (f[2] <= 1321.700012f) {
          return 2;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_85(const float *f) {
  if (f[5] <= 57.549999f) {
    if (f[0] <= 2550.400024f) {
      if (f[0] <= 2523.599976f) {
        if (f[5] <= 45.150000f) {
          if (f[2] <= 1258.549988f) {
            return 0;
          } else {
            if (f[5] <= 40.600000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[3] <= 10125.000000f) {
          if (f[3] <= 9540.000000f) {
            if (f[5] <= 41.350000f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            return 1;
          }
        } else {
          if (f[0] <= 2540.699951f) {
            if (f[5] <= 41.800001f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[4] <= 164.025002f) {
              return 0;
            } else {
              return 1;
            }
          }
        }
      }
    } else {
      if (f[5] <= 39.200001f) {
        if (f[4] <= 140.645004f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[1] <= 1.140500f) {
          if (f[4] <= 258.279991f) {
            if (f[2] <= 1280.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[0] <= 2542.100098f) {
      if (f[5] <= 60.700001f) {
        return 2;
      } else {
        return 2;
      }
    } else {
      if (f[2] <= 1302.000000f) {
        return 1;
      } else {
        if (f[2] <= 1314.750000f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_86(const float *f) {
  if (f[4] <= 257.885002f) {
    if (f[4] <= 158.280006f) {
      if (f[0] <= 2556.949951f) {
        if (f[2] <= 1266.150024f) {
          return 0;
        } else {
          if (f[1] <= 0.203500f) {
            if (f[1] <= 0.193000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[5] <= 40.500000f) {
          return 0;
        } else {
          if (f[1] <= 0.361000f) {
            return 1;
          } else {
            if (f[5] <= 51.050001f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    } else {
      if (f[0] <= 2721.899902f) {
        if (f[2] <= 1259.950012f) {
          if (f[0] <= 2487.350098f) {
            return 1;
          } else {
            if (f[0] <= 2509.149902f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 59.049999f) {
            if (f[2] <= 1270.250000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[1] <= 0.788500f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[1] <= 0.205500f) {
      return 2;
    } else {
      if (f[5] <= 54.000000f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_87(const float *f) {
  if (f[5] <= 59.650000f) {
    if (f[1] <= 0.282500f) {
      if (f[5] <= 43.150002f) {
        if (f[1] <= 0.195500f) {
          if (f[5] <= 41.199999f) {
            return 0;
          } else {
            if (f[0] <= 2511.849976f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[4] <= 160.799995f) {
            if (f[4] <= 136.024994f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 1;
          }
        }
      } else {
        if (f[4] <= 255.485001f) {
          return 1;
        } else {
          return 2;
        }
      }
    } else {
      if (f[5] <= 40.299999f) {
        if (f[2] <= 1280.849976f) {
          return 0;
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 275.074997f) {
          if (f[5] <= 57.549999f) {
            if (f[4] <= 255.024994f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2584.949951f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[0] <= 2627.250000f) {
      return 2;
    } else {
      if (f[1] <= 0.833500f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_88(const float *f) {
  if (f[5] <= 58.950001f) {
    if (f[4] <= 157.430000f) {
      if (f[5] <= 43.900002f) {
        if (f[5] <= 39.650000f) {
          return 0;
        } else {
          if (f[4] <= 138.025002f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[0] <= 2566.900024f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[0] <= 2538.650024f) {
        if (f[1] <= 0.160500f) {
          if (f[5] <= 40.900000f) {
            return 0;
          } else {
            if (f[4] <= 232.205002f) {
              return 1;
            } else {
              return 2;
            }
          }
        } else {
          return 0;
        }
      } else {
        if (f[5] <= 37.750000f) {
          return 0;
        } else {
          if (f[1] <= 1.050000f) {
            if (f[4] <= 254.339996f) {
              return 1;
            } else {
              return 2;
            }
          } else {
            if (f[0] <= 2722.449951f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    }
  } else {
    if (f[0] <= 2543.700073f) {
      return 2;
    } else {
      if (f[1] <= 0.772000f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_89(const float *f) {
  if (f[4] <= 263.704987f) {
    if (f[2] <= 1270.349976f) {
      if (f[1] <= 0.184000f) {
        if (f[5] <= 45.250000f) {
          if (f[5] <= 41.000000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 52.949999f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[4] <= 174.654999f) {
          if (f[3] <= 12198.000000f) {
            if (f[5] <= 36.599998f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      }
    } else {
      if (f[4] <= 136.050003f) {
        if (f[0] <= 2587.950073f) {
          if (f[5] <= 42.050001f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 1.118500f) {
          if (f[5] <= 63.549999f) {
            if (f[0] <= 2581.850098f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          if (f[5] <= 64.900002f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  } else {
    if (f[1] <= 0.191000f) {
      return 2;
    } else {
      if (f[2] <= 1324.799988f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_90(const float *f) {
  if (f[1] <= 0.274500f) {
    if (f[5] <= 43.300001f) {
      if (f[1] <= 0.212500f) {
        if (f[0] <= 2475.550049f) {
          return 0;
        } else {
          if (f[4] <= 171.584999f) {
            if (f[5] <= 42.049999f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        if (f[2] <= 1270.150024f) {
          return 0;
        } else {
          if (f[4] <= 142.904999f) {
            return 0;
          } else {
            return 0;
          }
        }
      }
    } else {
      if (f[4] <= 238.399994f) {
        if (f[1] <= 0.105500f) {
          return 1;
        } else {
          if (f[4] <= 177.355003f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[2] <= 1262.700012f) {
          return 2;
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[0] <= 2666.299927f) {
      if (f[2] <= 1285.849976f) {
        if (f[3] <= 10230.500000f) {
          if (f[0] <= 2559.000000f) {
            return 1;
          } else {
            if (f[1] <= 0.364000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 40.600000f) {
            return 0;
          } else {
            return 1;
          }
        }
      } else {
        if (f[5] <= 58.900000f) {
          if (f[1] <= 0.594500f) {
            if (f[4] <= 133.699997f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2660.700073f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 62.900000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    } else {
      if (f[5] <= 50.900000f) {
        return 1;
      } else {
        if (f[3] <= 13107.000000f) {
          return 2;
        } else {
          if (f[3] <= 13471.000000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_91(const float *f) {
  if (f[1] <= 0.279500f) {
    if (f[4] <= 177.029999f) {
      if (f[5] <= 44.950001f) {
        return 0;
      } else {
        return 1;
      }
    } else {
      if (f[2] <= 1262.350037f) {
        if (f[5] <= 53.200001f) {
          return 1;
        } else {
          if (f[4] <= 262.235001f) {
            return 2;
          } else {
            return 2;
          }
        }
      } else {
        return 1;
      }
    }
  } else {
    if (f[4] <= 256.294991f) {
      if (f[0] <= 2721.899902f) {
        if (f[5] <= 39.200001f) {
          if (f[0] <= 2580.600098f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          if (f[5] <= 60.849998f) {
            if (f[5] <= 40.450001f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        return 2;
      }
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_92(const float *f) {
  if (f[1] <= 0.278500f) {
    if (f[0] <= 2520.800049f) {
      if (f[5] <= 44.400000f) {
        return 0;
      } else {
        if (f[5] <= 54.800001f) {
          return 1;
        } else {
          if (f[3] <= 13569.000000f) {
            return 2;
          } else {
            if (f[3] <= 13792.000000f) {
              return 2;
            } else {
              return 2;
            }
          }
        }
      }
    } else {
      if (f[4] <= 172.500000f) {
        if (f[0] <= 2536.700073f) {
          if (f[5] <= 39.850000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 0;
        }
      } else {
        if (f[4] <= 337.794998f) {
          if (f[4] <= 187.025002f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[5] <= 57.699999f) {
      if (f[0] <= 2573.800049f) {
        if (f[4] <= 144.360001f) {
          if (f[1] <= 0.371500f) {
            if (f[1] <= 0.352000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[5] <= 41.699999f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        if (f[4] <= 284.864990f) {
          if (f[5] <= 39.100000f) {
            return 0;
          } else {
            if (f[4] <= 253.449997f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    } else {
      if (f[0] <= 2595.949951f) {
        return 1;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_93(const float *f) {
  if (f[5] <= 56.150000f) {
    if (f[4] <= 160.415001f) {
      if (f[5] <= 43.300001f) {
        if (f[1] <= 0.446500f) {
          if (f[5] <= 40.750000f) {
            return 0;
          } else {
            if (f[2] <= 1267.100037f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 0.366000f) {
          return 1;
        } else {
          return 1;
        }
      }
    } else {
      if (f[1] <= 0.114000f) {
        if (f[5] <= 40.900000f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[1] <= 0.875500f) {
          if (f[2] <= 1271.750000f) {
            if (f[2] <= 1264.700012f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            if (f[5] <= 39.100000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          if (f[5] <= 52.600000f) {
            return 1;
          } else {
            return 2;
          }
        }
      }
    }
  } else {
    if (f[4] <= 221.070000f) {
      if (f[5] <= 62.800001f) {
        if (f[3] <= 11040.000000f) {
          return 1;
        } else {
          return 1;
        }
      } else {
        return 2;
      }
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_94(const float *f) {
  if (f[5] <= 40.950001f) {
    if (f[1] <= 0.609000f) {
      if (f[2] <= 1270.500000f) {
        return 0;
      } else {
        if (f[1] <= 0.226500f) {
          return 0;
        } else {
          if (f[5] <= 38.600000f) {
            return 0;
          } else {
            return 0;
          }
        }
      }
    } else {
      return 1;
    }
  } else {
    if (f[4] <= 253.445000f) {
      if (f[2] <= 1353.450012f) {
        if (f[5] <= 62.800001f) {
          if (f[1] <= 0.115500f) {
            if (f[1] <= -0.011000f) {
              return 1;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 42.500000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    } else {
      if (f[5] <= 55.949999f) {
        return 2;
      } else {
        return 2;
      }
    }
  }
}

static inline int drill_model_predict_tree_95(const float *f) {
  if (f[5] <= 59.000000f) {
    if (f[0] <= 2552.299927f) {
      if (f[5] <= 42.750000f) {
        if (f[0] <= 2472.900024f) {
          return 0;
        } else {
          if (f[1] <= 0.197500f) {
            if (f[4] <= 169.395004f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[5] <= 40.199999f) {
              return 0;
            } else {
              return 0;
            }
          }
        }
      } else {
        if (f[0] <= 2524.700073f) {
          return 1;
        } else {
          if (f[3] <= 13750.000000f) {
            return 1;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[4] <= 131.434998f) {
        if (f[5] <= 40.150002f) {
          return 0;
        } else {
          return 1;
        }
      } else {
        if (f[0] <= 2704.700073f) {
          if (f[4] <= 146.250000f) {
            if (f[1] <= 0.453500f) {
              return 0;
            } else {
              return 1;
            }
          } else {
            if (f[0] <= 2674.349976f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[4] <= 189.615005f) {
      return 2;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_96(const float *f) {
  if (f[5] <= 42.049999f) {
    if (f[1] <= 0.388500f) {
      if (f[1] <= 0.277500f) {
        if (f[1] <= 0.222000f) {
          if (f[5] <= 41.000000f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.236000f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[1] <= 0.341000f) {
          if (f[5] <= 39.049999f) {
            return 0;
          } else {
            return 1;
          }
        } else {
          return 0;
        }
      }
    } else {
      if (f[2] <= 1303.649963f) {
        return 1;
      } else {
        return 1;
      }
    }
  } else {
    if (f[1] <= 0.126000f) {
      if (f[2] <= 1259.799988f) {
        if (f[4] <= 223.739998f) {
          return 1;
        } else {
          return 2;
        }
      } else {
        return 2;
      }
    } else {
      if (f[1] <= 0.834500f) {
        if (f[0] <= 2622.950073f) {
          if (f[4] <= 290.529999f) {
            if (f[4] <= 246.580002f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        } else {
          if (f[2] <= 1313.700012f) {
            return 2;
          } else {
            if (f[0] <= 2644.400024f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      } else {
        if (f[4] <= 233.509995f) {
          if (f[5] <= 56.000000f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[1] <= 0.926500f) {
            if (f[4] <= 258.279991f) {
              return 2;
            } else {
              return 2;
            }
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_97(const float *f) {
  if (f[5] <= 57.549999f) {
    if (f[0] <= 2551.949951f) {
      if (f[1] <= 0.188000f) {
        if (f[4] <= 175.865005f) {
          return 0;
        } else {
          if (f[4] <= 228.820000f) {
            if (f[1] <= 0.083000f) {
              return 1;
            } else {
              return 1;
            }
          } else {
            return 2;
          }
        }
      } else {
        if (f[5] <= 39.400000f) {
          return 0;
        } else {
          if (f[5] <= 42.750000f) {
            return 0;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[1] <= 0.443500f) {
        if (f[5] <= 41.850000f) {
          if (f[5] <= 36.799999f) {
            return 0;
          } else {
            return 0;
          }
        } else {
          return 1;
        }
      } else {
        if (f[5] <= 56.549999f) {
          if (f[0] <= 2689.349976f) {
            return 1;
          } else {
            return 1;
          }
        } else {
          return 2;
        }
      }
    }
  } else {
    if (f[3] <= 13132.500000f) {
      if (f[2] <= 1313.600037f) {
        return 2;
      } else {
        if (f[2] <= 1329.000000f) {
          return 2;
        } else {
          return 2;
        }
      }
    } else {
      if (f[2] <= 1272.549988f) {
        if (f[5] <= 62.099998f) {
          return 2;
        } else {
          return 2;
        }
      } else {
        if (f[4] <= 230.434998f) {
          return 1;
        } else {
          return 2;
        }
      }
    }
  }
}

static inline int drill_model_predict_tree_98(const float *f) {
  if (f[5] <= 58.049999f) {
    if (f[0] <= 2551.699951f) {
      if (f[2] <= 1261.900024f) {
        if (f[1] <= 0.107500f) {
          if (f[1] <= 0.102500f) {
            if (f[3] <= 11354.500000f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        } else {
          if (f[1] <= 0.113500f) {
            return 0;
          } else {
            return 0;
          }
        }
      } else {
        if (f[1] <= 0.135000f) {
          return 1;
        } else {
          if (f[4] <= 166.720001f) {
            if (f[0] <= 2547.699951f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            if (f[0] <= 2534.699951f) {
              return 1;
            } else {
              return 1;
            }
          }
        }
      }
    } else {
      if (f[4] <= 275.074997f) {
        if (f[5] <= 39.300001f) {
          if (f[3] <= 4775.500000f) {
            return 0;
          } else {
            if (f[5] <= 38.400000f) {
              return 0;
            } else {
              return 0;
            }
          }
        } else {
          if (f[5] <= 41.750000f) {
            return 1;
          } else {
            return 1;
          }
        }
      } else {
        return 2;
      }
    }
  } else {
    if (f[4] <= 188.550003f) {
      return 1;
    } else {
      return 2;
    }
  }
}

static inline int drill_model_predict_tree_99(const float *f) {
  if (f[5] <= 42.199999f) {
    if (f[4] <= 193.979996f) {
      if (f[1] <= 0.446500f) {
        if (f[4] <= 137.604996f) {
          return 0;
        } else {
          if (f[1] <= 0.334500f) {
            if (f[0] <= 2535.300049f) {
              return 0;
            } else {
              return 0;
            }
          } else {
            return 0;
          }
        }
      } else {
        return 0;
      }
    } else {
      return 1;
    }
  } else {
    if (f[4] <= 249.734993f) {
      if (f[4] <= 227.840004f) {
        if (f[5] <= 59.000000f) {
          if (f[2] <= 1253.349976f) {
            return 1;
          } else {
            if (f[3] <= 14902.500000f) {
              return 1;
            } else {
              return 1;
            }
          }
        } else {
          return 2;
        }
      } else {
        if (f[1] <= 0.641000f) {
          if (f[1] <= 0.197500f) {
            return 2;
          } else {
            return 1;
          }
        } else {
          if (f[1] <= 0.872000f) {
            return 2;
          } else {
            return 1;
          }
        }
      }
    } else {
      if (f[2] <= 1267.699951f) {
        return 2;
      } else {
        if (f[2] <= 1324.799988f) {
          if (f[2] <= 1311.400024f) {
            return 1;
          } else {
            return 2;
          }
        } else {
          if (f[5] <= 56.750000f) {
            return 2;
          } else {
            return 2;
          }
        }
      }
    }
  }
}

static inline int32_t drill_model_predict(const float *features, int n_features) {
  (void)n_features;
  int votes[3] = {0};
  votes[drill_model_predict_tree_0(features)]++;
  votes[drill_model_predict_tree_1(features)]++;
  votes[drill_model_predict_tree_2(features)]++;
  votes[drill_model_predict_tree_3(features)]++;
  votes[drill_model_predict_tree_4(features)]++;
  votes[drill_model_predict_tree_5(features)]++;
  votes[drill_model_predict_tree_6(features)]++;
  votes[drill_model_predict_tree_7(features)]++;
  votes[drill_model_predict_tree_8(features)]++;
  votes[drill_model_predict_tree_9(features)]++;
  votes[drill_model_predict_tree_10(features)]++;
  votes[drill_model_predict_tree_11(features)]++;
  votes[drill_model_predict_tree_12(features)]++;
  votes[drill_model_predict_tree_13(features)]++;
  votes[drill_model_predict_tree_14(features)]++;
  votes[drill_model_predict_tree_15(features)]++;
  votes[drill_model_predict_tree_16(features)]++;
  votes[drill_model_predict_tree_17(features)]++;
  votes[drill_model_predict_tree_18(features)]++;
  votes[drill_model_predict_tree_19(features)]++;
  votes[drill_model_predict_tree_20(features)]++;
  votes[drill_model_predict_tree_21(features)]++;
  votes[drill_model_predict_tree_22(features)]++;
  votes[drill_model_predict_tree_23(features)]++;
  votes[drill_model_predict_tree_24(features)]++;
  votes[drill_model_predict_tree_25(features)]++;
  votes[drill_model_predict_tree_26(features)]++;
  votes[drill_model_predict_tree_27(features)]++;
  votes[drill_model_predict_tree_28(features)]++;
  votes[drill_model_predict_tree_29(features)]++;
  votes[drill_model_predict_tree_30(features)]++;
  votes[drill_model_predict_tree_31(features)]++;
  votes[drill_model_predict_tree_32(features)]++;
  votes[drill_model_predict_tree_33(features)]++;
  votes[drill_model_predict_tree_34(features)]++;
  votes[drill_model_predict_tree_35(features)]++;
  votes[drill_model_predict_tree_36(features)]++;
  votes[drill_model_predict_tree_37(features)]++;
  votes[drill_model_predict_tree_38(features)]++;
  votes[drill_model_predict_tree_39(features)]++;
  votes[drill_model_predict_tree_40(features)]++;
  votes[drill_model_predict_tree_41(features)]++;
  votes[drill_model_predict_tree_42(features)]++;
  votes[drill_model_predict_tree_43(features)]++;
  votes[drill_model_predict_tree_44(features)]++;
  votes[drill_model_predict_tree_45(features)]++;
  votes[drill_model_predict_tree_46(features)]++;
  votes[drill_model_predict_tree_47(features)]++;
  votes[drill_model_predict_tree_48(features)]++;
  votes[drill_model_predict_tree_49(features)]++;
  votes[drill_model_predict_tree_50(features)]++;
  votes[drill_model_predict_tree_51(features)]++;
  votes[drill_model_predict_tree_52(features)]++;
  votes[drill_model_predict_tree_53(features)]++;
  votes[drill_model_predict_tree_54(features)]++;
  votes[drill_model_predict_tree_55(features)]++;
  votes[drill_model_predict_tree_56(features)]++;
  votes[drill_model_predict_tree_57(features)]++;
  votes[drill_model_predict_tree_58(features)]++;
  votes[drill_model_predict_tree_59(features)]++;
  votes[drill_model_predict_tree_60(features)]++;
  votes[drill_model_predict_tree_61(features)]++;
  votes[drill_model_predict_tree_62(features)]++;
  votes[drill_model_predict_tree_63(features)]++;
  votes[drill_model_predict_tree_64(features)]++;
  votes[drill_model_predict_tree_65(features)]++;
  votes[drill_model_predict_tree_66(features)]++;
  votes[drill_model_predict_tree_67(features)]++;
  votes[drill_model_predict_tree_68(features)]++;
  votes[drill_model_predict_tree_69(features)]++;
  votes[drill_model_predict_tree_70(features)]++;
  votes[drill_model_predict_tree_71(features)]++;
  votes[drill_model_predict_tree_72(features)]++;
  votes[drill_model_predict_tree_73(features)]++;
  votes[drill_model_predict_tree_74(features)]++;
  votes[drill_model_predict_tree_75(features)]++;
  votes[drill_model_predict_tree_76(features)]++;
  votes[drill_model_predict_tree_77(features)]++;
  votes[drill_model_predict_tree_78(features)]++;
  votes[drill_model_predict_tree_79(features)]++;
  votes[drill_model_predict_tree_80(features)]++;
  votes[drill_model_predict_tree_81(features)]++;
  votes[drill_model_predict_tree_82(features)]++;
  votes[drill_model_predict_tree_83(features)]++;
  votes[drill_model_predict_tree_84(features)]++;
  votes[drill_model_predict_tree_85(features)]++;
  votes[drill_model_predict_tree_86(features)]++;
  votes[drill_model_predict_tree_87(features)]++;
  votes[drill_model_predict_tree_88(features)]++;
  votes[drill_model_predict_tree_89(features)]++;
  votes[drill_model_predict_tree_90(features)]++;
  votes[drill_model_predict_tree_91(features)]++;
  votes[drill_model_predict_tree_92(features)]++;
  votes[drill_model_predict_tree_93(features)]++;
  votes[drill_model_predict_tree_94(features)]++;
  votes[drill_model_predict_tree_95(features)]++;
  votes[drill_model_predict_tree_96(features)]++;
  votes[drill_model_predict_tree_97(features)]++;
  votes[drill_model_predict_tree_98(features)]++;
  votes[drill_model_predict_tree_99(features)]++;
  int best_cls = 0;
  for (int i = 1; i < 3; i++) {
    if (votes[i] > votes[best_cls]) best_cls = i;
  }
  return best_cls;
}
#endif // DRILL_MODEL_H
