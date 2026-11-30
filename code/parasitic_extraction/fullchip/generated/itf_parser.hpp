/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_ITF_GENERATED_ITF_PARSER_HPP_INCLUDED
# define YY_ITF_GENERATED_ITF_PARSER_HPP_INCLUDED
/* Debug traces.  */
#ifndef ITF_DEBUG
# if defined YYDEBUG
#if YYDEBUG
#   define ITF_DEBUG 1
#  else
#   define ITF_DEBUG 0
#  endif
# else /* ! defined YYDEBUG */
#  define ITF_DEBUG 0
# endif /* ! defined YYDEBUG */
#endif  /* ! defined ITF_DEBUG */
#if ITF_DEBUG
extern int itf_debug;
#endif
/* "%code requires" blocks.  */
#line 4 "core/parser/itf/itf_parser.yy"


#include <string.h>

#include <iostream>
#include <string>
#include <vector>

#include "itfrData.hpp"
#include "itfrSettings.hpp"
#include "itfrCallBacks.hpp"


#line 71 "generated/itf_parser.hpp"

/* Token kinds.  */
#ifndef ITF_TOKENTYPE
# define ITF_TOKENTYPE
  enum itf_tokentype
  {
    ITF_EMPTY = -2,
    ITF_EOF = 0,                   /* "end of file"  */
    ITF_error = 256,               /* error  */
    ITF_UNDEF = 257,               /* "invalid token"  */
    K_TECHNOLOGY = 258,            /* K_TECHNOLOGY  */
    K_PROCESS_FOUNDRY = 259,       /* K_PROCESS_FOUNDRY  */
    K_GLOBAL_TEMPERATURE = 260,    /* K_GLOBAL_TEMPERATURE  */
    K_BACKGROUND_ER = 261,         /* K_BACKGROUND_ER  */
    K_HALF_NODE_SCALE_FACTOR = 262, /* K_HALF_NODE_SCALE_FACTOR  */
    K_PROCESS_NODE = 263,          /* K_PROCESS_NODE  */
    K_PROCESS_TYPE = 264,          /* K_PROCESS_TYPE  */
    K_PROCESS_VERSION = 265,       /* K_PROCESS_VERSION  */
    K_PROCESS_CORNER = 266,        /* K_PROCESS_CORNER  */
    K_REFERENCE_DIRECTION = 267,   /* K_REFERENCE_DIRECTION  */
    K_USE_SI_DENSITY = 268,        /* K_USE_SI_DENSITY  */
    K_YES = 269,                   /* K_YES  */
    K_NO = 270,                    /* K_NO  */
    K_DROP_FACTOR_LATERAL_SPACING = 271, /* K_DROP_FACTOR_LATERAL_SPACING  */
    K_DIELECTRIC = 272,            /* K_DIELECTRIC  */
    K_DIELECTRIC_LAYER = 273,      /* K_DIELECTRIC_LAYER  */
    K_ER = 274,                    /* K_ER  */
    K_THICKNESS = 275,             /* K_THICKNESS  */
    K_MEASURED_FROM = 276,         /* K_MEASURED_FROM  */
    K_MEASURED_FROM_CONDUCTOR = 277, /* K_MEASURED_FROM_CONDUCTOR  */
    K_TOP_OF_CHIP = 278,           /* K_TOP_OF_CHIP  */
    K_SW_T = 279,                  /* K_SW_T  */
    K_TW_T = 280,                  /* K_TW_T  */
    K_ASSOCIATED_CONDUCTOR = 281,  /* K_ASSOCIATED_CONDUCTOR  */
    K_IS_CONFORMAL = 282,          /* K_IS_CONFORMAL  */
    K_DAMAGE_THICKNESS = 283,      /* K_DAMAGE_THICKNESS  */
    K_DAMAGE_ER = 284,             /* K_DAMAGE_ER  */
    K_CONDUCTOR = 285,             /* K_CONDUCTOR  */
    K_IS_PLANAR = 286,             /* K_IS_PLANAR  */
    K_WMIN = 287,                  /* K_WMIN  */
    K_SMIN = 288,                  /* K_SMIN  */
    K_AIR_GAP_VS_SPACING = 289,    /* K_AIR_GAP_VS_SPACING  */
    K_SPACINGS = 290,              /* K_SPACINGS  */
    K_AIR_GAP_WIDTHS = 291,        /* K_AIR_GAP_WIDTHS  */
    K_AIR_GAP_THICKNESSES = 292,   /* K_AIR_GAP_THICKNESSES  */
    K_AIR_GAP_BOTTOM_HEIGHTS = 293, /* K_AIR_GAP_BOTTOM_HEIGHTS  */
    K_BOTTOM_DIELECTRIC_THICKNESS = 294, /* K_BOTTOM_DIELECTRIC_THICKNESS  */
    K_BOTTOM_DIELECTRIC_ER = 295,  /* K_BOTTOM_DIELECTRIC_ER  */
    K_BOTTOM_THICKNESS_VS_SI_WIDTH = 296, /* K_BOTTOM_THICKNESS_VS_SI_WIDTH  */
    K_RESISTIVE_ONLY = 297,        /* K_RESISTIVE_ONLY  */
    K_CAPACITIVE_ONLY = 298,       /* K_CAPACITIVE_ONLY  */
    K_T0 = 299,                    /* K_T0  */
    K_CRT1 = 300,                  /* K_CRT1  */
    K_CRT2 = 301,                  /* K_CRT2  */
    K_DROP_FACTOR = 302,           /* K_DROP_FACTOR  */
    K_ETCH = 303,                  /* K_ETCH  */
    K_CAPACITIVE_ONLY_ETCH = 304,  /* K_CAPACITIVE_ONLY_ETCH  */
    K_RESISTIVE_ONLY_ETCH = 305,   /* K_RESISTIVE_ONLY_ETCH  */
    K_ETCH_VS_WIDTH_AND_SPACING = 306, /* K_ETCH_VS_WIDTH_AND_SPACING  */
    K_WIDTHS = 307,                /* K_WIDTHS  */
    K_VALUES = 308,                /* K_VALUES  */
    K_ETCH_FROM_TOP = 309,         /* K_ETCH_FROM_TOP  */
    K_FILL_RATIO = 310,            /* K_FILL_RATIO  */
    K_FILL_SPACING = 311,          /* K_FILL_SPACING  */
    K_FILL_WIDTH = 312,            /* K_FILL_WIDTH  */
    K_FILL_TYPE = 313,             /* K_FILL_TYPE  */
    K_GROUNDED = 314,              /* K_GROUNDED  */
    K_FLOATING = 315,              /* K_FLOATING  */
    K_GATE_TO_CONTACT_SMIN = 316,  /* K_GATE_TO_CONTACT_SMIN  */
    K_GATE_TO_DIFFUSION_CAP = 317, /* K_GATE_TO_DIFFUSION_CAP  */
    K_NUMBER_OF_TABLES = 318,      /* K_NUMBER_OF_TABLES  */
    K_CONTACT_TO_CONTACT_SPACINGS = 319, /* K_CONTACT_TO_CONTACT_SPACINGS  */
    K_GATE_TO_CONTACT_SPACINGS = 320, /* K_GATE_TO_CONTACT_SPACINGS  */
    K_CAPS_PER_MICRON = 321,       /* K_CAPS_PER_MICRON  */
    K_THICKNESS_CHANGES = 322,     /* K_THICKNESS_CHANGES  */
    K_LAYER_TYPE = 323,            /* K_LAYER_TYPE  */
    K_POLYNOMIAL_BASED_THICKNESS_VARIATION = 324, /* K_POLYNOMIAL_BASED_THICKNESS_VARIATION  */
    K_DENSITY_POLYNOMIAL_ORDERS = 325, /* K_DENSITY_POLYNOMIAL_ORDERS  */
    K_WIDTH_POLYNOMIAL_ORDERS = 326, /* K_WIDTH_POLYNOMIAL_ORDERS  */
    K_WIDTH_RANGES = 327,          /* K_WIDTH_RANGES  */
    K_POLYNOMIAL_COEFFICIENTS = 328, /* K_POLYNOMIAL_COEFFICIENTS  */
    K_RPSQ = 329,                  /* K_RPSQ  */
    K_RHO = 330,                   /* K_RHO  */
    K_RPSQ_VS_SI_WIDTH = 331,      /* K_RPSQ_VS_SI_WIDTH  */
    K_RPSQ_VS_WIDTH_AND_SPACING = 332, /* K_RPSQ_VS_WIDTH_AND_SPACING  */
    K_WIDTH = 333,                 /* K_WIDTH  */
    K_SIDE_TANGENT = 334,          /* K_SIDE_TANGENT  */
    K_THICKNESS_VS_DENSITY = 335,  /* K_THICKNESS_VS_DENSITY  */
    K_THICKNESS_VS_WIDTH_AND_SPACING = 336, /* K_THICKNESS_VS_WIDTH_AND_SPACING  */
    K_TVF_ADJUSTMENT_TABLES = 337, /* K_TVF_ADJUSTMENT_TABLES  */
    K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING = 338, /* K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING  */
    K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD = 339, /* K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD  */
    K_VIA = 340,                   /* K_VIA  */
    K_FROM = 341,                  /* K_FROM  */
    K_TO = 342,                    /* K_TO  */
    K_CRT_VS_AREA = 343,           /* K_CRT_VS_AREA  */
    K_RPV = 344,                   /* K_RPV  */
    K_AREA = 345,                  /* K_AREA  */
    K_RPV_VS_AREA = 346,           /* K_RPV_VS_AREA  */
    K_ETCH_VS_WIDTH_AND_LENGTH = 347, /* K_ETCH_VS_WIDTH_AND_LENGTH  */
    K_DENSITY_BOX_WEIGHTING_FACTOR = 348, /* K_DENSITY_BOX_WEIGHTING_FACTOR  */
    K_ILD_VS_WIDTH_AND_SPACING = 349, /* K_ILD_VS_WIDTH_AND_SPACING  */
    K_DELTAPD = 350,               /* K_DELTAPD  */
    K_LENGTHS = 351,               /* K_LENGTHS  */
    K_RHO_VS_SI_WIDTH_AND_THICKNESS = 352, /* K_RHO_VS_SI_WIDTH_AND_THICKNESS  */
    K_RHO_VS_WIDTH_AND_SPACING = 353, /* K_RHO_VS_WIDTH_AND_SPACING  */
    K_ETCH_VS_CONTACT_AND_GATE_SPACINGS = 354, /* K_ETCH_VS_CONTACT_AND_GATE_SPACINGS  */
    K_CRT_VS_SI_WIDTH = 355,       /* K_CRT_VS_SI_WIDTH  */
    K_DENSITY_BOUNDS_VS_WIDTH = 356, /* K_DENSITY_BOUNDS_VS_WIDTH  */
    K_THICKNESS_BOUNDS = 357,      /* K_THICKNESS_BOUNDS  */
    K_DEVICE_TYPE = 358,           /* K_DEVICE_TYPE  */
    K_PARALLEL_TO_REFERENCE = 359, /* K_PARALLEL_TO_REFERENCE  */
    K_PERPENDICULAR_TO_REFERENCE = 360, /* K_PERPENDICULAR_TO_REFERENCE  */
    K_PARALLEL_TO_GATE = 361,      /* K_PARALLEL_TO_GATE  */
    K_BW_T = 362,                  /* K_BW_T  */
    K_LINKED_TO = 363,             /* K_LINKED_TO  */
    K_EXTENSIONMIN = 364,          /* K_EXTENSIONMIN  */
    K_RAISED_DIFFUSION_THICKNESS = 365, /* K_RAISED_DIFFUSION_THICKNESS  */
    K_RAISED_DIFFUSION_TO_GATE_SMIN = 366, /* K_RAISED_DIFFUSION_TO_GATE_SMIN  */
    K_MULTIGATE = 367,             /* K_MULTIGATE  */
    K_FIN_SPACING = 368,           /* K_FIN_SPACING  */
    K_FIN_WIDTH = 369,             /* K_FIN_WIDTH  */
    K_FIN_LENGTH = 370,            /* K_FIN_LENGTH  */
    K_FIN_THICKNESS = 371,         /* K_FIN_THICKNESS  */
    K_GATE_OXIDE_TOP_T = 372,      /* K_GATE_OXIDE_TOP_T  */
    K_GATE_OXIDE_SIDE_T = 373,     /* K_GATE_OXIDE_SIDE_T  */
    K_GATE_OXIDE_ER = 374,         /* K_GATE_OXIDE_ER  */
    K_GATE_POLY_TOP_T = 375,       /* K_GATE_POLY_TOP_T  */
    K_GATE_POLY_SIDE_T = 376,      /* K_GATE_POLY_SIDE_T  */
    K_CHANNEL_ER = 377,            /* K_CHANNEL_ER  */
    K_RAISED_DIFFUSION_GROWTH = 378, /* K_RAISED_DIFFUSION_GROWTH  */
    K_GATE_DIFFUSION_LAYER_PAIR = 379, /* K_GATE_DIFFUSION_LAYER_PAIR  */
    K_RPV_VS_WIDTH_AND_LENGTH = 380, /* K_RPV_VS_WIDTH_AND_LENGTH  */
    K_RAISED_DIFFUSION_ETCH = 381, /* K_RAISED_DIFFUSION_ETCH  */
    K_RAISED_DIFFUSION_GATE_SIDE_CONFORMAL_ER = 382, /* K_RAISED_DIFFUSION_GATE_SIDE_CONFORMAL_ER  */
    KEYWORD = 383,                 /* KEYWORD  */
    PROCESS_NAME = 384,            /* PROCESS_NAME  */
    NUMBER = 385                   /* NUMBER  */
  };
  typedef enum itf_tokentype itf_token_kind_t;
#endif

/* Value type.  */
#if ! defined ITF_STYPE && ! defined ITF_STYPE_IS_DECLARED
union ITF_STYPE
{
#line 29 "core/parser/itf/itf_parser.yy"

  double  dval;
  char*   string;
  void*   ent;

#line 224 "generated/itf_parser.hpp"

};
typedef union ITF_STYPE ITF_STYPE;
# define ITF_STYPE_IS_TRIVIAL 1
# define ITF_STYPE_IS_DECLARED 1
#endif

/* Location type.  */
#if ! defined ITF_LTYPE && ! defined ITF_LTYPE_IS_DECLARED
typedef struct ITF_LTYPE ITF_LTYPE;
struct ITF_LTYPE
{
  int first_line;
  int first_column;
  int last_line;
  int last_column;
};
# define ITF_LTYPE_IS_DECLARED 1
# define ITF_LTYPE_IS_TRIVIAL 1
#endif




int itf_parse (void);

/* "%code provides" blocks.  */
#line 18 "core/parser/itf/itf_parser.yy"


#undef YY_DECL
#define YY_DECL int itf_lex(ITF_STYPE* yylval_param, ITF_LTYPE* yylloc_param)
YY_DECL;

void itf_error(ITF_LTYPE*,
               const char*);


#line 263 "generated/itf_parser.hpp"

#endif /* !YY_ITF_GENERATED_ITF_PARSER_HPP_INCLUDED  */
