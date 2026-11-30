/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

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

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 2

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1

/* Substitute the type names.  */
#define YYSTYPE         ITF_STYPE
#define YYLTYPE         ITF_LTYPE
/* Substitute the variable and function names.  */
#define yyparse         itf_parse
#define yylex           itf_lex
#define yyerror         itf_error
#define yydebug         itf_debug
#define yynerrs         itf_nerrs


# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "itf_parser.hpp"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_K_TECHNOLOGY = 3,               /* K_TECHNOLOGY  */
  YYSYMBOL_K_PROCESS_FOUNDRY = 4,          /* K_PROCESS_FOUNDRY  */
  YYSYMBOL_K_GLOBAL_TEMPERATURE = 5,       /* K_GLOBAL_TEMPERATURE  */
  YYSYMBOL_K_BACKGROUND_ER = 6,            /* K_BACKGROUND_ER  */
  YYSYMBOL_K_HALF_NODE_SCALE_FACTOR = 7,   /* K_HALF_NODE_SCALE_FACTOR  */
  YYSYMBOL_K_PROCESS_NODE = 8,             /* K_PROCESS_NODE  */
  YYSYMBOL_K_PROCESS_TYPE = 9,             /* K_PROCESS_TYPE  */
  YYSYMBOL_K_PROCESS_VERSION = 10,         /* K_PROCESS_VERSION  */
  YYSYMBOL_K_PROCESS_CORNER = 11,          /* K_PROCESS_CORNER  */
  YYSYMBOL_K_REFERENCE_DIRECTION = 12,     /* K_REFERENCE_DIRECTION  */
  YYSYMBOL_K_USE_SI_DENSITY = 13,          /* K_USE_SI_DENSITY  */
  YYSYMBOL_K_YES = 14,                     /* K_YES  */
  YYSYMBOL_K_NO = 15,                      /* K_NO  */
  YYSYMBOL_K_DROP_FACTOR_LATERAL_SPACING = 16, /* K_DROP_FACTOR_LATERAL_SPACING  */
  YYSYMBOL_K_DIELECTRIC = 17,              /* K_DIELECTRIC  */
  YYSYMBOL_K_DIELECTRIC_LAYER = 18,        /* K_DIELECTRIC_LAYER  */
  YYSYMBOL_K_ER = 19,                      /* K_ER  */
  YYSYMBOL_K_THICKNESS = 20,               /* K_THICKNESS  */
  YYSYMBOL_K_MEASURED_FROM = 21,           /* K_MEASURED_FROM  */
  YYSYMBOL_K_MEASURED_FROM_CONDUCTOR = 22, /* K_MEASURED_FROM_CONDUCTOR  */
  YYSYMBOL_K_TOP_OF_CHIP = 23,             /* K_TOP_OF_CHIP  */
  YYSYMBOL_K_SW_T = 24,                    /* K_SW_T  */
  YYSYMBOL_K_TW_T = 25,                    /* K_TW_T  */
  YYSYMBOL_K_ASSOCIATED_CONDUCTOR = 26,    /* K_ASSOCIATED_CONDUCTOR  */
  YYSYMBOL_K_IS_CONFORMAL = 27,            /* K_IS_CONFORMAL  */
  YYSYMBOL_K_DAMAGE_THICKNESS = 28,        /* K_DAMAGE_THICKNESS  */
  YYSYMBOL_K_DAMAGE_ER = 29,               /* K_DAMAGE_ER  */
  YYSYMBOL_K_CONDUCTOR = 30,               /* K_CONDUCTOR  */
  YYSYMBOL_K_IS_PLANAR = 31,               /* K_IS_PLANAR  */
  YYSYMBOL_K_WMIN = 32,                    /* K_WMIN  */
  YYSYMBOL_K_SMIN = 33,                    /* K_SMIN  */
  YYSYMBOL_K_AIR_GAP_VS_SPACING = 34,      /* K_AIR_GAP_VS_SPACING  */
  YYSYMBOL_K_SPACINGS = 35,                /* K_SPACINGS  */
  YYSYMBOL_K_AIR_GAP_WIDTHS = 36,          /* K_AIR_GAP_WIDTHS  */
  YYSYMBOL_K_AIR_GAP_THICKNESSES = 37,     /* K_AIR_GAP_THICKNESSES  */
  YYSYMBOL_K_AIR_GAP_BOTTOM_HEIGHTS = 38,  /* K_AIR_GAP_BOTTOM_HEIGHTS  */
  YYSYMBOL_K_BOTTOM_DIELECTRIC_THICKNESS = 39, /* K_BOTTOM_DIELECTRIC_THICKNESS  */
  YYSYMBOL_K_BOTTOM_DIELECTRIC_ER = 40,    /* K_BOTTOM_DIELECTRIC_ER  */
  YYSYMBOL_K_BOTTOM_THICKNESS_VS_SI_WIDTH = 41, /* K_BOTTOM_THICKNESS_VS_SI_WIDTH  */
  YYSYMBOL_K_RESISTIVE_ONLY = 42,          /* K_RESISTIVE_ONLY  */
  YYSYMBOL_K_CAPACITIVE_ONLY = 43,         /* K_CAPACITIVE_ONLY  */
  YYSYMBOL_K_T0 = 44,                      /* K_T0  */
  YYSYMBOL_K_CRT1 = 45,                    /* K_CRT1  */
  YYSYMBOL_K_CRT2 = 46,                    /* K_CRT2  */
  YYSYMBOL_K_DROP_FACTOR = 47,             /* K_DROP_FACTOR  */
  YYSYMBOL_K_ETCH = 48,                    /* K_ETCH  */
  YYSYMBOL_K_CAPACITIVE_ONLY_ETCH = 49,    /* K_CAPACITIVE_ONLY_ETCH  */
  YYSYMBOL_K_RESISTIVE_ONLY_ETCH = 50,     /* K_RESISTIVE_ONLY_ETCH  */
  YYSYMBOL_K_ETCH_VS_WIDTH_AND_SPACING = 51, /* K_ETCH_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_WIDTHS = 52,                  /* K_WIDTHS  */
  YYSYMBOL_K_VALUES = 53,                  /* K_VALUES  */
  YYSYMBOL_K_ETCH_FROM_TOP = 54,           /* K_ETCH_FROM_TOP  */
  YYSYMBOL_K_FILL_RATIO = 55,              /* K_FILL_RATIO  */
  YYSYMBOL_K_FILL_SPACING = 56,            /* K_FILL_SPACING  */
  YYSYMBOL_K_FILL_WIDTH = 57,              /* K_FILL_WIDTH  */
  YYSYMBOL_K_FILL_TYPE = 58,               /* K_FILL_TYPE  */
  YYSYMBOL_K_GROUNDED = 59,                /* K_GROUNDED  */
  YYSYMBOL_K_FLOATING = 60,                /* K_FLOATING  */
  YYSYMBOL_K_GATE_TO_CONTACT_SMIN = 61,    /* K_GATE_TO_CONTACT_SMIN  */
  YYSYMBOL_K_GATE_TO_DIFFUSION_CAP = 62,   /* K_GATE_TO_DIFFUSION_CAP  */
  YYSYMBOL_K_NUMBER_OF_TABLES = 63,        /* K_NUMBER_OF_TABLES  */
  YYSYMBOL_K_CONTACT_TO_CONTACT_SPACINGS = 64, /* K_CONTACT_TO_CONTACT_SPACINGS  */
  YYSYMBOL_K_GATE_TO_CONTACT_SPACINGS = 65, /* K_GATE_TO_CONTACT_SPACINGS  */
  YYSYMBOL_K_CAPS_PER_MICRON = 66,         /* K_CAPS_PER_MICRON  */
  YYSYMBOL_K_THICKNESS_CHANGES = 67,       /* K_THICKNESS_CHANGES  */
  YYSYMBOL_K_LAYER_TYPE = 68,              /* K_LAYER_TYPE  */
  YYSYMBOL_K_POLYNOMIAL_BASED_THICKNESS_VARIATION = 69, /* K_POLYNOMIAL_BASED_THICKNESS_VARIATION  */
  YYSYMBOL_K_DENSITY_POLYNOMIAL_ORDERS = 70, /* K_DENSITY_POLYNOMIAL_ORDERS  */
  YYSYMBOL_K_WIDTH_POLYNOMIAL_ORDERS = 71, /* K_WIDTH_POLYNOMIAL_ORDERS  */
  YYSYMBOL_K_WIDTH_RANGES = 72,            /* K_WIDTH_RANGES  */
  YYSYMBOL_K_POLYNOMIAL_COEFFICIENTS = 73, /* K_POLYNOMIAL_COEFFICIENTS  */
  YYSYMBOL_K_RPSQ = 74,                    /* K_RPSQ  */
  YYSYMBOL_K_RHO = 75,                     /* K_RHO  */
  YYSYMBOL_K_RPSQ_VS_SI_WIDTH = 76,        /* K_RPSQ_VS_SI_WIDTH  */
  YYSYMBOL_K_RPSQ_VS_WIDTH_AND_SPACING = 77, /* K_RPSQ_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_WIDTH = 78,                   /* K_WIDTH  */
  YYSYMBOL_K_SIDE_TANGENT = 79,            /* K_SIDE_TANGENT  */
  YYSYMBOL_K_THICKNESS_VS_DENSITY = 80,    /* K_THICKNESS_VS_DENSITY  */
  YYSYMBOL_K_THICKNESS_VS_WIDTH_AND_SPACING = 81, /* K_THICKNESS_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_TVF_ADJUSTMENT_TABLES = 82,   /* K_TVF_ADJUSTMENT_TABLES  */
  YYSYMBOL_K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING = 83, /* K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD = 84, /* K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD  */
  YYSYMBOL_K_VIA = 85,                     /* K_VIA  */
  YYSYMBOL_K_FROM = 86,                    /* K_FROM  */
  YYSYMBOL_K_TO = 87,                      /* K_TO  */
  YYSYMBOL_K_CRT_VS_AREA = 88,             /* K_CRT_VS_AREA  */
  YYSYMBOL_K_RPV = 89,                     /* K_RPV  */
  YYSYMBOL_K_AREA = 90,                    /* K_AREA  */
  YYSYMBOL_K_RPV_VS_AREA = 91,             /* K_RPV_VS_AREA  */
  YYSYMBOL_K_ETCH_VS_WIDTH_AND_LENGTH = 92, /* K_ETCH_VS_WIDTH_AND_LENGTH  */
  YYSYMBOL_K_DENSITY_BOX_WEIGHTING_FACTOR = 93, /* K_DENSITY_BOX_WEIGHTING_FACTOR  */
  YYSYMBOL_K_ILD_VS_WIDTH_AND_SPACING = 94, /* K_ILD_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_DELTAPD = 95,                 /* K_DELTAPD  */
  YYSYMBOL_K_LENGTHS = 96,                 /* K_LENGTHS  */
  YYSYMBOL_K_RHO_VS_SI_WIDTH_AND_THICKNESS = 97, /* K_RHO_VS_SI_WIDTH_AND_THICKNESS  */
  YYSYMBOL_K_RHO_VS_WIDTH_AND_SPACING = 98, /* K_RHO_VS_WIDTH_AND_SPACING  */
  YYSYMBOL_K_ETCH_VS_CONTACT_AND_GATE_SPACINGS = 99, /* K_ETCH_VS_CONTACT_AND_GATE_SPACINGS  */
  YYSYMBOL_K_CRT_VS_SI_WIDTH = 100,        /* K_CRT_VS_SI_WIDTH  */
  YYSYMBOL_K_DENSITY_BOUNDS_VS_WIDTH = 101, /* K_DENSITY_BOUNDS_VS_WIDTH  */
  YYSYMBOL_K_THICKNESS_BOUNDS = 102,       /* K_THICKNESS_BOUNDS  */
  YYSYMBOL_K_DEVICE_TYPE = 103,            /* K_DEVICE_TYPE  */
  YYSYMBOL_K_PARALLEL_TO_REFERENCE = 104,  /* K_PARALLEL_TO_REFERENCE  */
  YYSYMBOL_K_PERPENDICULAR_TO_REFERENCE = 105, /* K_PERPENDICULAR_TO_REFERENCE  */
  YYSYMBOL_K_PARALLEL_TO_GATE = 106,       /* K_PARALLEL_TO_GATE  */
  YYSYMBOL_K_BW_T = 107,                   /* K_BW_T  */
  YYSYMBOL_K_LINKED_TO = 108,              /* K_LINKED_TO  */
  YYSYMBOL_K_EXTENSIONMIN = 109,           /* K_EXTENSIONMIN  */
  YYSYMBOL_K_RAISED_DIFFUSION_THICKNESS = 110, /* K_RAISED_DIFFUSION_THICKNESS  */
  YYSYMBOL_K_RAISED_DIFFUSION_TO_GATE_SMIN = 111, /* K_RAISED_DIFFUSION_TO_GATE_SMIN  */
  YYSYMBOL_K_MULTIGATE = 112,              /* K_MULTIGATE  */
  YYSYMBOL_K_FIN_SPACING = 113,            /* K_FIN_SPACING  */
  YYSYMBOL_K_FIN_WIDTH = 114,              /* K_FIN_WIDTH  */
  YYSYMBOL_K_FIN_LENGTH = 115,             /* K_FIN_LENGTH  */
  YYSYMBOL_K_FIN_THICKNESS = 116,          /* K_FIN_THICKNESS  */
  YYSYMBOL_K_GATE_OXIDE_TOP_T = 117,       /* K_GATE_OXIDE_TOP_T  */
  YYSYMBOL_K_GATE_OXIDE_SIDE_T = 118,      /* K_GATE_OXIDE_SIDE_T  */
  YYSYMBOL_K_GATE_OXIDE_ER = 119,          /* K_GATE_OXIDE_ER  */
  YYSYMBOL_K_GATE_POLY_TOP_T = 120,        /* K_GATE_POLY_TOP_T  */
  YYSYMBOL_K_GATE_POLY_SIDE_T = 121,       /* K_GATE_POLY_SIDE_T  */
  YYSYMBOL_K_CHANNEL_ER = 122,             /* K_CHANNEL_ER  */
  YYSYMBOL_K_RAISED_DIFFUSION_GROWTH = 123, /* K_RAISED_DIFFUSION_GROWTH  */
  YYSYMBOL_K_GATE_DIFFUSION_LAYER_PAIR = 124, /* K_GATE_DIFFUSION_LAYER_PAIR  */
  YYSYMBOL_K_RPV_VS_WIDTH_AND_LENGTH = 125, /* K_RPV_VS_WIDTH_AND_LENGTH  */
  YYSYMBOL_K_RAISED_DIFFUSION_ETCH = 126,  /* K_RAISED_DIFFUSION_ETCH  */
  YYSYMBOL_K_RAISED_DIFFUSION_GATE_SIDE_CONFORMAL_ER = 127, /* K_RAISED_DIFFUSION_GATE_SIDE_CONFORMAL_ER  */
  YYSYMBOL_KEYWORD = 128,                  /* KEYWORD  */
  YYSYMBOL_PROCESS_NAME = 129,             /* PROCESS_NAME  */
  YYSYMBOL_NUMBER = 130,                   /* NUMBER  */
  YYSYMBOL_131_ = 131,                     /* '='  */
  YYSYMBOL_132_ = 132,                     /* '{'  */
  YYSYMBOL_133_ = 133,                     /* '}'  */
  YYSYMBOL_134_ = 134,                     /* '('  */
  YYSYMBOL_135_ = 135,                     /* ','  */
  YYSYMBOL_136_ = 136,                     /* ')'  */
  YYSYMBOL_YYACCEPT = 137,                 /* $accept  */
  YYSYMBOL_itf_file = 138,                 /* itf_file  */
  YYSYMBOL_itf_statements = 139,           /* itf_statements  */
  YYSYMBOL_itf_statement = 140,            /* itf_statement  */
  YYSYMBOL_file_optional = 141,            /* file_optional  */
  YYSYMBOL_tech = 142,                     /* tech  */
  YYSYMBOL_global_temperature = 143,       /* global_temperature  */
  YYSYMBOL_background_er = 144,            /* background_er  */
  YYSYMBOL_half_node_scale_factor = 145,   /* half_node_scale_factor  */
  YYSYMBOL_use_si_density = 146,           /* use_si_density  */
  YYSYMBOL_use_si_density_value = 147,     /* use_si_density_value  */
  YYSYMBOL_drop_factor_lateral_spacing = 148, /* drop_factor_lateral_spacing  */
  YYSYMBOL_process_foundry = 149,          /* process_foundry  */
  YYSYMBOL_process_node = 150,             /* process_node  */
  YYSYMBOL_process_type = 151,             /* process_type  */
  YYSYMBOL_process_version = 152,          /* process_version  */
  YYSYMBOL_process_corner = 153,           /* process_corner  */
  YYSYMBOL_reference_direction = 154,      /* reference_direction  */
  YYSYMBOL_dielectric = 155,               /* dielectric  */
  YYSYMBOL_156_1 = 156,                    /* $@1  */
  YYSYMBOL_157_2 = 157,                    /* $@2  */
  YYSYMBOL_layer_name = 158,               /* layer_name  */
  YYSYMBOL_dielectric_properties = 159,    /* dielectric_properties  */
  YYSYMBOL_dielectric_property = 160,      /* dielectric_property  */
  YYSYMBOL_er = 161,                       /* er  */
  YYSYMBOL_thickness = 162,                /* thickness  */
  YYSYMBOL_diel_measured_from = 163,       /* diel_measured_from  */
  YYSYMBOL_measured_from = 164,            /* measured_from  */
  YYSYMBOL_measured_from_value = 165,      /* measured_from_value  */
  YYSYMBOL_sw_t = 166,                     /* sw_t  */
  YYSYMBOL_tw_t = 167,                     /* tw_t  */
  YYSYMBOL_associated_conductor = 168,     /* associated_conductor  */
  YYSYMBOL_damage = 169,                   /* damage  */
  YYSYMBOL_bw_t = 170,                     /* bw_t  */
  YYSYMBOL_conductor = 171,                /* conductor  */
  YYSYMBOL_172_3 = 172,                    /* $@3  */
  YYSYMBOL_conductor_properties = 173,     /* conductor_properties  */
  YYSYMBOL_conductor_property = 174,       /* conductor_property  */
  YYSYMBOL_wmin = 175,                     /* wmin  */
  YYSYMBOL_smin = 176,                     /* smin  */
  YYSYMBOL_air_gap_vs_spacing = 177,       /* air_gap_vs_spacing  */
  YYSYMBOL_spacings = 178,                 /* spacings  */
  YYSYMBOL_float_list = 179,               /* float_list  */
  YYSYMBOL_air_gap_widths = 180,           /* air_gap_widths  */
  YYSYMBOL_air_gap_thicknesses = 181,      /* air_gap_thicknesses  */
  YYSYMBOL_air_gap_bottom_heights = 182,   /* air_gap_bottom_heights  */
  YYSYMBOL_bottom_dielectric_property = 183, /* bottom_dielectric_property  */
  YYSYMBOL_bottom_thickness_vs_si_width = 184, /* bottom_thickness_vs_si_width  */
  YYSYMBOL_bottom_thickness_vs_si_width_type = 185, /* bottom_thickness_vs_si_width_type  */
  YYSYMBOL_float_pair_list = 186,          /* float_pair_list  */
  YYSYMBOL_t0 = 187,                       /* t0  */
  YYSYMBOL_crt_stmt = 188,                 /* crt_stmt  */
  YYSYMBOL_crt1 = 189,                     /* crt1  */
  YYSYMBOL_crt2 = 190,                     /* crt2  */
  YYSYMBOL_crt_vs_si_width = 191,          /* crt_vs_si_width  */
  YYSYMBOL_siw_crt1_crt2_list = 192,       /* siw_crt1_crt2_list  */
  YYSYMBOL_density_box_weight_factor = 193, /* density_box_weight_factor  */
  YYSYMBOL_s_w_list = 194,                 /* s_w_list  */
  YYSYMBOL_drop_factor = 195,              /* drop_factor  */
  YYSYMBOL_etch_stmt = 196,                /* etch_stmt  */
  YYSYMBOL_etch_vs_width_and_spacing = 197, /* etch_vs_width_and_spacing  */
  YYSYMBOL_198_4 = 198,                    /* $@4  */
  YYSYMBOL_etch_effect_type = 199,         /* etch_effect_type  */
  YYSYMBOL_apply_etch_to = 200,            /* apply_etch_to  */
  YYSYMBOL_widths = 201,                   /* widths  */
  YYSYMBOL_values = 202,                   /* values  */
  YYSYMBOL_fill_stmt = 203,                /* fill_stmt  */
  YYSYMBOL_fill_type = 204,                /* fill_type  */
  YYSYMBOL_gate_to_contact_smin = 205,     /* gate_to_contact_smin  */
  YYSYMBOL_gate_to_diffusion_cap = 206,    /* gate_to_diffusion_cap  */
  YYSYMBOL_number_of_tables = 207,         /* number_of_tables  */
  YYSYMBOL_model_list = 208,               /* model_list  */
  YYSYMBOL_model = 209,                    /* model  */
  YYSYMBOL_210_5 = 210,                    /* $@5  */
  YYSYMBOL_model_name = 211,               /* model_name  */
  YYSYMBOL_contact_to_contact_spacings = 212, /* contact_to_contact_spacings  */
  YYSYMBOL_gate_to_contact_spacings = 213, /* gate_to_contact_spacings  */
  YYSYMBOL_caps_per_micron = 214,          /* caps_per_micron  */
  YYSYMBOL_ild_vs_width_and_spacing = 215, /* ild_vs_width_and_spacing  */
  YYSYMBOL_216_6 = 216,                    /* $@6  */
  YYSYMBOL_ild_diel_layer_token = 217,     /* ild_diel_layer_token  */
  YYSYMBOL_thickness_changes = 218,        /* thickness_changes  */
  YYSYMBOL_layer_type = 219,               /* layer_type  */
  YYSYMBOL_layer_type_value = 220,         /* layer_type_value  */
  YYSYMBOL_polynomial_based_thickness_variation = 221, /* polynomial_based_thickness_variation  */
  YYSYMBOL_polynomial_based_thickness_variation_options = 222, /* polynomial_based_thickness_variation_options  */
  YYSYMBOL_polynomial_based_thickness_variation_option = 223, /* polynomial_based_thickness_variation_option  */
  YYSYMBOL_density_polynomial_orders = 224, /* density_polynomial_orders  */
  YYSYMBOL_equal_op = 225,                 /* equal_op  */
  YYSYMBOL_width_polynomial_orders = 226,  /* width_polynomial_orders  */
  YYSYMBOL_width_ranges = 227,             /* width_ranges  */
  YYSYMBOL_int_comma_list = 228,           /* int_comma_list  */
  YYSYMBOL_float_comma_list = 229,         /* float_comma_list  */
  YYSYMBOL_polynomial_valueicients_lists = 230, /* polynomial_valueicients_lists  */
  YYSYMBOL_density_bounds_vs_width = 231,  /* density_bounds_vs_width  */
  YYSYMBOL_tuple_3_list = 232,             /* tuple_3_list  */
  YYSYMBOL_thickness_bounds = 233,         /* thickness_bounds  */
  YYSYMBOL_rpsq_stmt = 234,                /* rpsq_stmt  */
  YYSYMBOL_rho = 235,                      /* rho  */
  YYSYMBOL_rpsq_vs_si_width = 236,         /* rpsq_vs_si_width  */
  YYSYMBOL_rpsq_vs_width_and_spacing = 237, /* rpsq_vs_width_and_spacing  */
  YYSYMBOL_238_7 = 238,                    /* $@7  */
  YYSYMBOL_rho_vs_si_width_and_thickness = 239, /* rho_vs_si_width_and_thickness  */
  YYSYMBOL_240_8 = 240,                    /* $@8  */
  YYSYMBOL_width_list = 241,               /* width_list  */
  YYSYMBOL_thickness_list = 242,           /* thickness_list  */
  YYSYMBOL_rho_vs_width_and_spacing = 243, /* rho_vs_width_and_spacing  */
  YYSYMBOL_244_9 = 244,                    /* $@9  */
  YYSYMBOL_side_tangent = 245,             /* side_tangent  */
  YYSYMBOL_thickness_vs_density = 246,     /* thickness_vs_density  */
  YYSYMBOL_thickness_vs_density_type = 247, /* thickness_vs_density_type  */
  YYSYMBOL_thickness_vs_width_and_spacing = 248, /* thickness_vs_width_and_spacing  */
  YYSYMBOL_249_10 = 249,                   /* $@10  */
  YYSYMBOL_thickness_vs_width_and_spacing_type = 250, /* thickness_vs_width_and_spacing_type  */
  YYSYMBOL_tvf_adjustment_tables = 251,    /* tvf_adjustment_tables  */
  YYSYMBOL_bottom_thickness_vs_width_and_others = 252, /* bottom_thickness_vs_width_and_others  */
  YYSYMBOL_bottom_thickness_vs_width_and_other = 253, /* bottom_thickness_vs_width_and_other  */
  YYSYMBOL_bottom_thickness_vs_width_and_spacing = 254, /* bottom_thickness_vs_width_and_spacing  */
  YYSYMBOL_255_11 = 255,                   /* $@11  */
  YYSYMBOL_bottom_thickness_vs_width_and_deltapd = 256, /* bottom_thickness_vs_width_and_deltapd  */
  YYSYMBOL_257_12 = 257,                   /* $@12  */
  YYSYMBOL_deltapd = 258,                  /* deltapd  */
  YYSYMBOL_device_type = 259,              /* device_type  */
  YYSYMBOL_keyword_list = 260,             /* keyword_list  */
  YYSYMBOL_name_token = 261,               /* name_token  */
  YYSYMBOL_linked_to = 262,                /* linked_to  */
  YYSYMBOL_extensionmin = 263,             /* extensionmin  */
  YYSYMBOL_raised_diffusion_thickness = 264, /* raised_diffusion_thickness  */
  YYSYMBOL_raised_diffusion_to_gate_smin = 265, /* raised_diffusion_to_gate_smin  */
  YYSYMBOL_raised_diffusion_etch = 266,    /* raised_diffusion_etch  */
  YYSYMBOL_raised_diffusion_gate_side_conformal_er = 267, /* raised_diffusion_gate_side_conformal_er  */
  YYSYMBOL_ignored_statement = 268,        /* ignored_statement  */
  YYSYMBOL_ignored_block = 269,            /* ignored_block  */
  YYSYMBOL_ignored_items = 270,            /* ignored_items  */
  YYSYMBOL_ignored_item = 271,             /* ignored_item  */
  YYSYMBOL_ignored_tuple = 272,            /* ignored_tuple  */
  YYSYMBOL_ignored_value = 273,            /* ignored_value  */
  YYSYMBOL_ignored_atom = 274,             /* ignored_atom  */
  YYSYMBOL_ignored_keyword = 275,          /* ignored_keyword  */
  YYSYMBOL_multigate = 276,                /* multigate  */
  YYSYMBOL_multigate_properties = 277,     /* multigate_properties  */
  YYSYMBOL_multigate_property = 278,       /* multigate_property  */
  YYSYMBOL_fin_spacing = 279,              /* fin_spacing  */
  YYSYMBOL_fin_width = 280,                /* fin_width  */
  YYSYMBOL_fin_length = 281,               /* fin_length  */
  YYSYMBOL_fin_thickness = 282,            /* fin_thickness  */
  YYSYMBOL_gate_oxide_top_t = 283,         /* gate_oxide_top_t  */
  YYSYMBOL_gate_oxide_side_t = 284,        /* gate_oxide_side_t  */
  YYSYMBOL_gate_oxide_er = 285,            /* gate_oxide_er  */
  YYSYMBOL_gate_poly_top_t = 286,          /* gate_poly_top_t  */
  YYSYMBOL_gate_poly_side_t = 287,         /* gate_poly_side_t  */
  YYSYMBOL_channel_er = 288,               /* channel_er  */
  YYSYMBOL_raised_diffusion_growth = 289,  /* raised_diffusion_growth  */
  YYSYMBOL_gate_diffusion_layer_pair = 290, /* gate_diffusion_layer_pair  */
  YYSYMBOL_gate_diffusion_layer_pair_list = 291, /* gate_diffusion_layer_pair_list  */
  YYSYMBOL_via = 292,                      /* via  */
  YYSYMBOL_293_13 = 293,                   /* $@13  */
  YYSYMBOL_via_properties = 294,           /* via_properties  */
  YYSYMBOL_via_property = 295,             /* via_property  */
  YYSYMBOL_from = 296,                     /* from  */
  YYSYMBOL_to = 297,                       /* to  */
  YYSYMBOL_via_wmin = 298,                 /* via_wmin  */
  YYSYMBOL_via_smin = 299,                 /* via_smin  */
  YYSYMBOL_via_layer_type = 300,           /* via_layer_type  */
  YYSYMBOL_via_side_tangent = 301,         /* via_side_tangent  */
  YYSYMBOL_crt_property = 302,             /* crt_property  */
  YYSYMBOL_crt_vs_area = 303,              /* crt_vs_area  */
  YYSYMBOL_area_crt1_crt2_list = 304,      /* area_crt1_crt2_list  */
  YYSYMBOL_rho_property = 305,             /* rho_property  */
  YYSYMBOL_rpv = 306,                      /* rpv  */
  YYSYMBOL_area = 307,                     /* area  */
  YYSYMBOL_rpv_vs_area = 308,              /* rpv_vs_area  */
  YYSYMBOL_area_rpv_list = 309,            /* area_rpv_list  */
  YYSYMBOL_etch_property = 310,            /* etch_property  */
  YYSYMBOL_etch_vs_contact_and_gate_spacings = 311, /* etch_vs_contact_and_gate_spacings  */
  YYSYMBOL_312_14 = 312,                   /* $@14  */
  YYSYMBOL_etch_vs_contact_and_gate_spacings_property = 313, /* etch_vs_contact_and_gate_spacings_property  */
  YYSYMBOL_table = 314,                    /* table  */
  YYSYMBOL_name_tables = 315,              /* name_tables  */
  YYSYMBOL_table_name = 316,               /* table_name  */
  YYSYMBOL_etch_vs_width_and_length = 317, /* etch_vs_width_and_length  */
  YYSYMBOL_318_15 = 318,                   /* $@15  */
  YYSYMBOL_319_16 = 319,                   /* $@16  */
  YYSYMBOL_320_17 = 320,                   /* $@17  */
  YYSYMBOL_321_18 = 321,                   /* $@18  */
  YYSYMBOL_etch_width_length_effect_type = 322, /* etch_width_length_effect_type  */
  YYSYMBOL_rpv_vs_width_and_length = 323   /* rpv_vs_width_and_length  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 39 "core/parser/itf/itf_parser.yy"


namespace itf {

extern itfrData* itfData;

template <typename Callback, typename Value>
void InvokeCallback(Callback callback,
                    itfCallBackType type,
                    Value value)
{
  if (callback) {
    (*callback)(type, value, itfSettings->user_data);
  }
}

void InvokeStringCallback(itfrStringCbFnType callback,
                          itfCallBackType type,
                          const std::string& value)
{
  if (callback) {
    (*callback)(type, value.empty() ? nullptr : value.c_str(), itfSettings->user_data);
  }
}

// var
std::string v_layer_name;
std::string v_measured_from;
std::string v_model_name;
std::string v_table_name;
std::string v_etch_effect_type;
float v_thickness;
float v_sw_t;
float v_tw_t;
float v_t0;
float v_crt1;
float v_crt2;
float v_rho;
int v_number_of_tables;
std::vector<int> v_int_list;
std::vector<float> v_float_list;
std::vector<std::pair<float, float>> v_float_pair_list;
itf2DLUT<float, float, float> v_lut;
itf2DLUT<float, float, std::pair<float, float>> v_etch_wlv_lut;
unsigned v_is_lut_working = 0;
unsigned v_flag_dielectric = 0;

#line 481 "generated/itf_parser.cpp"


#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined ITF_LTYPE_IS_TRIVIAL && ITF_LTYPE_IS_TRIVIAL \
             && defined ITF_STYPE_IS_TRIVIAL && ITF_STYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
  YYLTYPE yyls_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE) \
             + YYSIZEOF (YYLTYPE)) \
      + 2 * YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  3
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1041

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  137
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  187
/* YYNRULES -- Number of rules.  */
#define YYNRULES  483
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  861

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   385


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
     134,   136,     2,     2,   135,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   131,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,   132,     2,   133,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79,    80,    81,    82,    83,    84,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,   108,   109,   110,   111,   112,   113,   114,
     115,   116,   117,   118,   119,   120,   121,   122,   123,   124,
     125,   126,   127,   128,   129,   130
};

#if ITF_DEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,   127,   127,   131,   132,   136,   137,   142,   147,   148,
     153,   157,   161,   165,   169,   173,   177,   181,   185,   189,
     193,   197,   201,   208,   212,   219,   227,   235,   243,   250,
     251,   255,   263,   267,   274,   281,   285,   292,   299,   303,
     310,   314,   322,   326,   321,   338,   339,   343,   344,   348,
     349,   350,   351,   355,   356,   360,   364,   365,   369,   374,
     379,   380,   381,   385,   389,   390,   394,   398,   402,   406,
     415,   423,   422,   432,   433,   437,   438,   439,   440,   441,
     442,   443,   444,   445,   446,   447,   448,   455,   456,   457,
     458,   459,   460,   461,   462,   463,   464,   465,   466,   467,
     468,   469,   470,   471,   472,   473,   474,   475,   476,   480,
     487,   494,   503,   515,   519,   523,   531,   539,   547,   556,
     565,   569,   576,   578,   580,   584,   591,   592,   593,   597,
     604,   611,   618,   622,   626,   630,   636,   640,   644,   648,
     655,   657,   659,   665,   664,   679,   680,   681,   682,   686,
     687,   688,   689,   693,   701,   709,   711,   713,   715,   719,
     721,   726,   733,   743,   750,   751,   756,   755,   773,   774,
     778,   786,   794,   803,   802,   822,   823,   827,   835,   839,
     843,   853,   855,   859,   860,   864,   872,   873,   877,   885,
     893,   894,   895,   899,   900,   901,   905,   913,   917,   923,
     928,   932,   939,   940,   941,   942,   943,   944,   948,   952,
     963,   962,   981,   980,   998,  1006,  1015,  1014,  1032,  1034,
    1038,  1047,  1049,  1051,  1056,  1055,  1074,  1076,  1078,  1082,
    1088,  1089,  1093,  1094,  1099,  1098,  1117,  1116,  1134,  1142,
    1148,  1150,  1154,  1155,  1159,  1166,  1170,  1177,  1184,  1188,
    1192,  1193,  1194,  1198,  1202,  1203,  1207,  1208,  1209,  1210,
    1211,  1215,  1219,  1220,  1221,  1225,  1226,  1227,  1231,  1232,
    1233,  1234,  1235,  1236,  1237,  1238,  1239,  1240,  1241,  1242,
    1243,  1244,  1245,  1246,  1247,  1248,  1249,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,  1259,  1260,  1261,  1262,
    1263,  1264,  1265,  1266,  1267,  1268,  1269,  1270,  1271,  1272,
    1273,  1274,  1275,  1276,  1277,  1278,  1279,  1280,  1281,  1282,
    1283,  1284,  1285,  1286,  1287,  1288,  1289,  1290,  1291,  1292,
    1293,  1294,  1295,  1296,  1297,  1298,  1299,  1300,  1301,  1302,
    1303,  1304,  1305,  1306,  1307,  1308,  1309,  1310,  1311,  1312,
    1313,  1314,  1315,  1316,  1317,  1318,  1319,  1320,  1321,  1322,
    1323,  1324,  1325,  1326,  1327,  1328,  1329,  1330,  1331,  1332,
    1333,  1334,  1335,  1336,  1337,  1338,  1339,  1340,  1341,  1342,
    1343,  1344,  1345,  1346,  1347,  1348,  1349,  1350,  1351,  1352,
    1353,  1354,  1355,  1359,  1366,  1368,  1372,  1373,  1374,  1375,
    1376,  1377,  1378,  1379,  1380,  1381,  1382,  1383,  1384,  1388,
    1392,  1396,  1400,  1404,  1408,  1412,  1416,  1420,  1424,  1428,
    1432,  1438,  1440,  1445,  1444,  1454,  1455,  1459,  1460,  1461,
    1462,  1463,  1464,  1465,  1466,  1467,  1468,  1469,  1470,  1474,
    1481,  1488,  1495,  1502,  1509,  1513,  1520,  1524,  1525,  1526,
    1530,  1536,  1540,  1544,  1545,  1546,  1547,  1551,  1558,  1565,
    1571,  1573,  1577,  1578,  1585,  1586,  1592,  1591,  1605,  1610,
    1618,  1624,  1634,  1638,  1639,  1644,  1649,  1654,  1659,  1643,
    1672,  1673,  1675,  1679
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if ITF_DEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "K_TECHNOLOGY",
  "K_PROCESS_FOUNDRY", "K_GLOBAL_TEMPERATURE", "K_BACKGROUND_ER",
  "K_HALF_NODE_SCALE_FACTOR", "K_PROCESS_NODE", "K_PROCESS_TYPE",
  "K_PROCESS_VERSION", "K_PROCESS_CORNER", "K_REFERENCE_DIRECTION",
  "K_USE_SI_DENSITY", "K_YES", "K_NO", "K_DROP_FACTOR_LATERAL_SPACING",
  "K_DIELECTRIC", "K_DIELECTRIC_LAYER", "K_ER", "K_THICKNESS",
  "K_MEASURED_FROM", "K_MEASURED_FROM_CONDUCTOR", "K_TOP_OF_CHIP",
  "K_SW_T", "K_TW_T", "K_ASSOCIATED_CONDUCTOR", "K_IS_CONFORMAL",
  "K_DAMAGE_THICKNESS", "K_DAMAGE_ER", "K_CONDUCTOR", "K_IS_PLANAR",
  "K_WMIN", "K_SMIN", "K_AIR_GAP_VS_SPACING", "K_SPACINGS",
  "K_AIR_GAP_WIDTHS", "K_AIR_GAP_THICKNESSES", "K_AIR_GAP_BOTTOM_HEIGHTS",
  "K_BOTTOM_DIELECTRIC_THICKNESS", "K_BOTTOM_DIELECTRIC_ER",
  "K_BOTTOM_THICKNESS_VS_SI_WIDTH", "K_RESISTIVE_ONLY",
  "K_CAPACITIVE_ONLY", "K_T0", "K_CRT1", "K_CRT2", "K_DROP_FACTOR",
  "K_ETCH", "K_CAPACITIVE_ONLY_ETCH", "K_RESISTIVE_ONLY_ETCH",
  "K_ETCH_VS_WIDTH_AND_SPACING", "K_WIDTHS", "K_VALUES", "K_ETCH_FROM_TOP",
  "K_FILL_RATIO", "K_FILL_SPACING", "K_FILL_WIDTH", "K_FILL_TYPE",
  "K_GROUNDED", "K_FLOATING", "K_GATE_TO_CONTACT_SMIN",
  "K_GATE_TO_DIFFUSION_CAP", "K_NUMBER_OF_TABLES",
  "K_CONTACT_TO_CONTACT_SPACINGS", "K_GATE_TO_CONTACT_SPACINGS",
  "K_CAPS_PER_MICRON", "K_THICKNESS_CHANGES", "K_LAYER_TYPE",
  "K_POLYNOMIAL_BASED_THICKNESS_VARIATION", "K_DENSITY_POLYNOMIAL_ORDERS",
  "K_WIDTH_POLYNOMIAL_ORDERS", "K_WIDTH_RANGES",
  "K_POLYNOMIAL_COEFFICIENTS", "K_RPSQ", "K_RHO", "K_RPSQ_VS_SI_WIDTH",
  "K_RPSQ_VS_WIDTH_AND_SPACING", "K_WIDTH", "K_SIDE_TANGENT",
  "K_THICKNESS_VS_DENSITY", "K_THICKNESS_VS_WIDTH_AND_SPACING",
  "K_TVF_ADJUSTMENT_TABLES", "K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING",
  "K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD", "K_VIA", "K_FROM", "K_TO",
  "K_CRT_VS_AREA", "K_RPV", "K_AREA", "K_RPV_VS_AREA",
  "K_ETCH_VS_WIDTH_AND_LENGTH", "K_DENSITY_BOX_WEIGHTING_FACTOR",
  "K_ILD_VS_WIDTH_AND_SPACING", "K_DELTAPD", "K_LENGTHS",
  "K_RHO_VS_SI_WIDTH_AND_THICKNESS", "K_RHO_VS_WIDTH_AND_SPACING",
  "K_ETCH_VS_CONTACT_AND_GATE_SPACINGS", "K_CRT_VS_SI_WIDTH",
  "K_DENSITY_BOUNDS_VS_WIDTH", "K_THICKNESS_BOUNDS", "K_DEVICE_TYPE",
  "K_PARALLEL_TO_REFERENCE", "K_PERPENDICULAR_TO_REFERENCE",
  "K_PARALLEL_TO_GATE", "K_BW_T", "K_LINKED_TO", "K_EXTENSIONMIN",
  "K_RAISED_DIFFUSION_THICKNESS", "K_RAISED_DIFFUSION_TO_GATE_SMIN",
  "K_MULTIGATE", "K_FIN_SPACING", "K_FIN_WIDTH", "K_FIN_LENGTH",
  "K_FIN_THICKNESS", "K_GATE_OXIDE_TOP_T", "K_GATE_OXIDE_SIDE_T",
  "K_GATE_OXIDE_ER", "K_GATE_POLY_TOP_T", "K_GATE_POLY_SIDE_T",
  "K_CHANNEL_ER", "K_RAISED_DIFFUSION_GROWTH",
  "K_GATE_DIFFUSION_LAYER_PAIR", "K_RPV_VS_WIDTH_AND_LENGTH",
  "K_RAISED_DIFFUSION_ETCH", "K_RAISED_DIFFUSION_GATE_SIDE_CONFORMAL_ER",
  "KEYWORD", "PROCESS_NAME", "NUMBER", "'='", "'{'", "'}'", "'('", "','",
  "')'", "$accept", "itf_file", "itf_statements", "itf_statement",
  "file_optional", "tech", "global_temperature", "background_er",
  "half_node_scale_factor", "use_si_density", "use_si_density_value",
  "drop_factor_lateral_spacing", "process_foundry", "process_node",
  "process_type", "process_version", "process_corner",
  "reference_direction", "dielectric", "$@1", "$@2", "layer_name",
  "dielectric_properties", "dielectric_property", "er", "thickness",
  "diel_measured_from", "measured_from", "measured_from_value", "sw_t",
  "tw_t", "associated_conductor", "damage", "bw_t", "conductor", "$@3",
  "conductor_properties", "conductor_property", "wmin", "smin",
  "air_gap_vs_spacing", "spacings", "float_list", "air_gap_widths",
  "air_gap_thicknesses", "air_gap_bottom_heights",
  "bottom_dielectric_property", "bottom_thickness_vs_si_width",
  "bottom_thickness_vs_si_width_type", "float_pair_list", "t0", "crt_stmt",
  "crt1", "crt2", "crt_vs_si_width", "siw_crt1_crt2_list",
  "density_box_weight_factor", "s_w_list", "drop_factor", "etch_stmt",
  "etch_vs_width_and_spacing", "$@4", "etch_effect_type", "apply_etch_to",
  "widths", "values", "fill_stmt", "fill_type", "gate_to_contact_smin",
  "gate_to_diffusion_cap", "number_of_tables", "model_list", "model",
  "$@5", "model_name", "contact_to_contact_spacings",
  "gate_to_contact_spacings", "caps_per_micron",
  "ild_vs_width_and_spacing", "$@6", "ild_diel_layer_token",
  "thickness_changes", "layer_type", "layer_type_value",
  "polynomial_based_thickness_variation",
  "polynomial_based_thickness_variation_options",
  "polynomial_based_thickness_variation_option",
  "density_polynomial_orders", "equal_op", "width_polynomial_orders",
  "width_ranges", "int_comma_list", "float_comma_list",
  "polynomial_valueicients_lists", "density_bounds_vs_width",
  "tuple_3_list", "thickness_bounds", "rpsq_stmt", "rho",
  "rpsq_vs_si_width", "rpsq_vs_width_and_spacing", "$@7",
  "rho_vs_si_width_and_thickness", "$@8", "width_list", "thickness_list",
  "rho_vs_width_and_spacing", "$@9", "side_tangent",
  "thickness_vs_density", "thickness_vs_density_type",
  "thickness_vs_width_and_spacing", "$@10",
  "thickness_vs_width_and_spacing_type", "tvf_adjustment_tables",
  "bottom_thickness_vs_width_and_others",
  "bottom_thickness_vs_width_and_other",
  "bottom_thickness_vs_width_and_spacing", "$@11",
  "bottom_thickness_vs_width_and_deltapd", "$@12", "deltapd",
  "device_type", "keyword_list", "name_token", "linked_to", "extensionmin",
  "raised_diffusion_thickness", "raised_diffusion_to_gate_smin",
  "raised_diffusion_etch", "raised_diffusion_gate_side_conformal_er",
  "ignored_statement", "ignored_block", "ignored_items", "ignored_item",
  "ignored_tuple", "ignored_value", "ignored_atom", "ignored_keyword",
  "multigate", "multigate_properties", "multigate_property", "fin_spacing",
  "fin_width", "fin_length", "fin_thickness", "gate_oxide_top_t",
  "gate_oxide_side_t", "gate_oxide_er", "gate_poly_top_t",
  "gate_poly_side_t", "channel_er", "raised_diffusion_growth",
  "gate_diffusion_layer_pair", "gate_diffusion_layer_pair_list", "via",
  "$@13", "via_properties", "via_property", "from", "to", "via_wmin",
  "via_smin", "via_layer_type", "via_side_tangent", "crt_property",
  "crt_vs_area", "area_crt1_crt2_list", "rho_property", "rpv", "area",
  "rpv_vs_area", "area_rpv_list", "etch_property",
  "etch_vs_contact_and_gate_spacings", "$@14",
  "etch_vs_contact_and_gate_spacings_property", "table", "name_tables",
  "table_name", "etch_vs_width_and_length", "$@15", "$@16", "$@17", "$@18",
  "etch_width_length_effect_type", "rpv_vs_width_and_length", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-653)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
    -653,    18,   108,  -653,  -102,   -92,   -61,   -57,   -42,   -26,
     -24,    -5,     4,    22,    71,    79,  -653,   -66,   -66,   -41,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,   -71,  -653,
    -653,  -653,   -19,    11,   -81,   -48,    34,    46,    60,    89,
      63,    70,   193,   111,   -66,  -653,  -653,  -653,  -653,   123,
     907,  -653,   136,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,   147,   158,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
     774,  -653,   159,  -653,  -653,    28,   640,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,   201,   270,   161,   162,   165,
     166,   169,   174,   175,   176,   177,   182,   186,   188,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,    72,   187,   191,   192,  -653,
     194,   195,   199,   202,   170,   204,   205,   206,   208,   209,
     211,   212,  -653,   215,   216,   217,   219,   220,   200,   221,
     222,   224,   232,   233,  -653,   235,   172,  -653,   236,   238,
    -653,  -653,  -653,   239,   240,   243,   244,   245,   246,   247,
     248,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,   249,   250,   251,   252,   253,   254,
     255,   256,   258,   259,   260,  -653,  -653,   261,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,   223,   234,   237,   257,   264,   266,   267,
     271,   272,   274,   275,  -653,   269,  -653,   278,   279,  -653,
     280,   281,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,   276,    -6,   -66,   283,   284,   289,
     285,  -653,  -653,   286,   287,   290,   291,   292,   293,   294,
     295,   -23,   296,   297,   298,   157,   299,   328,   213,   346,
     300,   301,  -653,   302,   -82,  -653,  -653,   303,   181,  -653,
    -653,   304,   305,   306,  -653,  -653,   -66,   309,   310,   311,
     312,   313,   314,   315,   316,   -66,   -65,   -66,   -66,  -653,
     317,   319,  -653,   183,   376,   336,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,    95,   320,   321,
     322,   323,   324,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
     326,   397,   415,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,    90,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,   325,  -653,  -653,  -653,   330,   391,  -653,  -653,
      97,   289,  -653,   333,  -653,  -653,  -653,   332,   -74,   105,
     226,   387,   289,   120,   -91,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,   337,  -653,  -653,   127,
    -653,  -653,   131,  -653,  -653,   334,   338,   339,  -653,  -653,
    -653,  -653,  -653,   439,  -653,  -653,   340,   432,   342,   133,
    -653,  -653,  -653,   343,   344,   -78,  -653,   345,   330,   404,
    -653,   348,   427,   347,   138,   289,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,   350,  -653,  -653,   352,   349,   464,   427,
    -653,   355,  -653,  -653,   351,  -653,   357,  -653,   358,   393,
     210,  -653,  -103,   359,   -62,  -653,   360,   453,   363,  -653,
     289,  -653,  -653,  -653,  -653,  -653,  -653,  -653,   362,   330,
    -653,  -108,   364,   442,   367,  -653,   427,   366,   368,   -95,
     -66,  -653,   369,   442,   442,   -89,   372,   370,   371,   375,
     377,  -653,   434,   378,  -653,   -55,  -653,   373,  -653,  -653,
     -54,  -653,   380,   381,  -653,   427,   383,   -50,  -653,   384,
     431,   374,   388,  -653,   385,   386,   389,   442,   289,   413,
     390,   392,   427,   -49,  -653,   394,   395,   399,   400,   396,
     401,   403,  -653,  -653,   156,   402,   442,  -653,   461,  -653,
    -653,   -29,  -653,  -653,   442,   456,   405,  -653,   -27,  -653,
     330,   -86,  -653,   406,     1,  -653,  -653,  -653,   408,   427,
     407,   427,  -653,   409,   289,  -653,     3,  -653,  -653,   410,
     412,  -653,   414,   416,    25,    29,  -653,  -653,   411,  -653,
    -653,   418,  -653,    33,   420,   434,  -653,  -653,    35,   419,
     422,   423,  -653,  -653,  -653,  -653,  -653,  -653,    39,  -653,
     442,  -653,   442,  -653,   454,  -653,  -653,   426,   428,  -653,
    -653,  -653,   456,    40,  -653,  -653,  -653,   457,   424,  -653,
    -653,  -653,   430,  -653,   429,    41,   433,   425,   435,   436,
     437,   472,   438,  -653,    45,   443,   441,  -653,    47,   153,
     440,  -653,  -653,  -653,  -653,  -653,  -653,  -653,   444,  -653,
     482,  -653,  -653,  -653,  -653,   447,   445,    51,  -653,   448,
      52,   449,  -653,  -653,    53,  -653,  -653,   451,  -653,    57,
     446,   483,   450,  -653,   452,  -653,  -653,   155,  -653,   455,
    -653
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
       4,     0,     2,     1,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    42,     0,     0,     0,
     242,   243,     3,     5,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,     6,     7,     0,    10,
       8,     9,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    45,    46,    71,   423,     0,
       0,   255,     0,   251,    24,    23,    32,    33,    25,    26,
      27,    34,    35,    36,    37,    38,    39,    40,    41,    29,
      30,    28,    31,    43,     0,     0,   395,   286,   287,   293,
     294,   295,   288,   289,   290,   291,   292,   296,   268,   269,
     297,   281,   282,   298,   299,   300,   301,   270,   302,   303,
     304,   305,   306,   307,   283,   308,   309,   310,   311,   312,
     313,   314,   315,   316,   317,   318,   271,   272,   319,   320,
     321,   322,   323,   274,   273,   324,   325,   326,   275,   327,
     328,   329,   330,   276,   277,   331,   332,   333,   334,   335,
     336,   337,   338,   339,   340,   341,   342,   343,   344,   345,
     346,   347,   348,   349,   350,   351,   352,   353,   354,   284,
     355,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,   366,   367,   368,   369,   370,   371,   372,   278,   279,
     280,   373,   374,   375,   376,   377,   285,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   388,   389,   390,
     391,   392,   265,   255,   266,   263,   264,   250,   262,   267,
       0,   252,     0,    74,   426,     0,     0,   259,   253,   260,
     257,   254,   258,   256,    48,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   393,
     408,   394,   396,   397,   398,   399,   400,   401,   402,   403,
     404,   405,   406,   407,   261,     0,     0,     0,     0,    91,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   143,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   210,     0,   223,   224,     0,     0,
     173,   212,   216,     0,     0,     0,     0,     0,     0,     0,
       0,    72,    77,    93,   101,    73,    75,    76,    78,    79,
      80,    81,    82,   126,   127,   128,    83,    84,    85,    86,
      87,    88,    89,    90,    92,    94,    95,   203,   204,   205,
     206,   207,    96,    97,    98,    99,   100,   102,   103,   104,
     105,   106,   107,   108,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   475,   466,     0,   424,   449,
     446,   447,   463,   453,   436,   438,   425,   427,   428,   429,
     430,   431,   432,   433,   448,   434,   454,   455,   456,   435,
     462,   464,   437,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   422,     0,    55,     0,     0,    54,
       0,     0,    44,    47,    49,    50,    51,    60,    61,    62,
      52,    53,    56,    57,     0,     0,     0,     0,     0,     0,
       0,   120,   121,     0,     0,     0,     0,     0,     0,     0,
       0,   148,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   124,     0,     0,   221,   222,     0,   228,   231,
     138,     0,     0,     0,   134,   241,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   452,
       0,     0,   461,   482,     0,     0,   409,   410,   411,   412,
     413,   414,   415,   416,   417,   418,   419,     0,     0,     0,
       0,     0,     0,    59,    65,    64,    63,    68,   109,   110,
       0,     0,     0,   124,   125,   129,   130,   139,   140,   141,
     142,   145,   146,   147,   152,   155,   156,   157,   159,   160,
     158,   161,     0,   165,   179,   178,   187,     0,   202,   208,
       0,     0,   218,     0,   124,   226,   227,     0,     0,     0,
       0,     0,     0,     0,     0,   244,   245,   246,   247,   248,
     249,   441,   442,   465,   443,   444,     0,   439,   440,     0,
     457,   458,     0,   480,   481,     0,     0,     0,   420,   241,
      58,    66,    67,     0,    70,   114,     0,     0,     0,     0,
     149,   150,   151,     0,     0,     0,   186,     0,   187,     0,
     209,     0,     0,     0,     0,     0,   234,   236,   229,   230,
     232,   233,   135,     0,   175,   176,     0,     0,     0,     0,
     131,     0,   239,   240,     0,   450,     0,   459,     0,     0,
       0,   114,     0,     0,     0,   114,     0,     0,     0,   119,
       0,   163,   168,   169,   162,   164,   166,   192,     0,   187,
     197,     0,     0,     0,     0,   220,     0,     0,     0,     0,
       0,   114,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   472,     0,     0,   468,     0,   421,     0,   113,   112,
       0,   114,     0,     0,   118,     0,     0,     0,   192,     0,
     182,     0,     0,   114,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   114,     0,     0,     0,     0,     0,
       0,     0,   114,   114,   469,     0,     0,   467,     0,    69,
     115,     0,   114,   111,     0,     0,   191,   185,     0,   195,
     187,     0,   123,     0,     0,   114,   211,   219,     0,     0,
       0,     0,   137,     0,     0,   214,     0,   213,   217,     0,
       0,   445,     0,     0,     0,     0,   473,   474,     0,   114,
     470,     0,   116,     0,     0,     0,   190,   188,     0,     0,
       0,     0,   180,   181,   183,   184,   122,   153,     0,   225,
       0,   114,     0,   136,     0,   215,   133,     0,     0,   460,
     476,   170,     0,     0,   114,   117,   144,     0,   194,   189,
     195,   200,     0,   154,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   171,     0,     0,     0,   193,     0,     0,
       0,   235,   238,   237,   114,   174,   132,   451,     0,   471,
       0,   114,   167,   196,   198,     0,     0,     0,   114,     0,
       0,     0,   201,   177,     0,   114,   172,     0,   477,     0,
       0,     0,     0,   199,     0,   483,   124,     0,   478,     0,
     479
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,   -18,  -653,  -653,  -653,   273,  -653,   327,  -653,  -653,
    -653,   329,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -538,  -627,  -653,  -653,  -653,  -653,  -653,  -653,  -512,
     308,  -653,   331,   353,  -653,  -653,  -653,  -653,  -653,  -653,
     354,  -653,  -653,  -653,  -612,  -652,  -653,  -653,  -653,  -653,
     -69,  -653,  -653,  -653,  -653,  -177,  -202,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -593,  -653,
    -653,  -124,  -235,  -653,  -653,  -653,  -653,  -653,   361,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,   365,   -10,   -17,  -653,  -653,  -653,  -653,  -653,
    -653,  -212,   -32,   382,  -653,   525,  -653,   526,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653,  -205,  -653,  -653,
    -653,  -653,  -653,  -653,  -653,  -653,  -653
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     1,     2,    22,    23,    24,    25,    26,    27,    28,
      81,    29,    30,    31,    32,    33,    34,    35,    36,    54,
     222,    57,   265,   413,   414,   312,   416,   313,   506,   418,
     419,   314,   421,   422,    37,    84,   235,   315,   316,   317,
     318,   511,   634,   587,   637,   683,   319,   320,   433,   540,
     321,   322,   323,   324,   325,   553,   326,   549,   327,   328,
     329,   441,   524,   593,   653,   695,   330,   530,   331,   332,
     533,   595,   645,   686,   646,   672,   716,   816,   333,   461,
     616,   808,   334,   535,   335,   731,   773,   537,   597,   599,
     650,   687,   768,   690,   774,   819,   775,   336,   337,   338,
     339,   453,   340,   462,   618,   663,   341,   463,   342,   343,
     457,   344,   458,   547,   345,   548,   609,   610,   657,   611,
     658,   741,   346,   554,    38,   347,   348,   349,   350,   351,
     352,    39,   230,   220,   231,   232,   217,   233,   219,    40,
     225,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,   262,   263,   497,    41,    85,   236,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   569,   385,   386,
     387,   388,   572,   389,   390,   484,   673,   674,   714,   758,
     391,   483,   811,   851,   859,   575,   392
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      58,   589,    59,   602,   675,   648,    63,   664,   680,   606,
     607,   705,   706,   250,   619,   770,   771,   504,     3,   521,
     522,    62,   691,   353,   375,    20,    21,   692,   215,    42,
     221,   523,   604,   676,   703,   700,    83,    20,    21,    43,
     701,   707,   622,   214,   697,   738,   708,   772,   542,    68,
     642,   643,   543,   423,   721,   644,   689,    20,    21,   608,
      60,    61,    55,    56,   760,   565,   734,   656,   678,   566,
      44,   679,   764,   724,    45,   678,   678,   746,   718,   720,
     726,   678,    69,   727,   745,   754,   755,    20,    21,    46,
     744,   405,   266,   267,   406,   763,   407,   408,   268,   409,
     410,   678,   685,   726,   762,    47,   767,    48,   778,    64,
      65,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    55,    56,    15,    16,    49,   780,   804,   782,
     806,   678,   793,   678,   777,    50,   785,   769,    17,    66,
      67,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,    51,   805,   678,    20,    21,   790,   678,
     739,   249,   791,   678,    70,   798,   795,   814,   799,   678,
     678,   678,   803,   813,   822,   678,    71,   798,   830,   411,
     833,   678,   678,   678,   843,   846,   848,   678,    72,    73,
     852,    75,    76,    18,   590,   591,   592,   837,    77,    78,
      20,    21,    52,   214,   840,   412,   784,    79,    80,   214,
      53,   844,   431,   432,   455,   456,   528,   529,   849,    74,
      19,   266,   267,   545,   546,   573,   574,   268,   578,   579,
     600,   601,   269,   270,   271,   272,    20,    21,   612,   613,
     273,    82,   274,   614,   615,   275,   276,   277,   278,   279,
     280,   281,   282,   620,   621,    86,   283,   284,   285,   286,
     625,   626,   287,   288,   627,   628,   639,   601,    61,   289,
     290,   655,   601,   532,   670,   291,   292,   293,   294,   223,
     295,   296,   297,   298,   756,   757,   834,   835,   858,   601,
     224,   234,   393,   394,   299,   300,   395,   396,   301,   302,
     397,   303,   354,   355,   304,   398,   399,   400,   401,   305,
     306,   307,   308,   402,   275,   276,   277,   403,   424,   356,
     404,   282,   425,   426,   510,   427,   428,   309,   310,    20,
      21,   429,   447,   430,   311,   434,   435,   436,   357,   437,
     438,   534,   439,   440,   857,   292,   442,   443,   444,   358,
     445,   446,   448,   486,   449,   450,   359,   360,   361,   362,
     363,   364,   365,   451,   487,   452,   454,   488,   459,   366,
     460,   464,   465,   304,   466,   467,   468,   469,   470,   471,
     472,   473,   474,   475,   476,   477,   478,   489,   479,   480,
     481,   532,   482,   485,   490,   367,   491,   492,    20,    21,
     498,   493,   494,   368,   495,   496,   503,   505,   507,   499,
     500,   501,   502,   508,   509,   512,   536,   514,   513,   576,
     515,   516,   517,   518,   519,   520,   525,   526,   527,   531,
     538,   539,   577,   586,   541,   544,   550,   551,   552,   556,
     557,   558,   559,   560,   561,   562,   563,   570,   555,   571,
     580,   581,   582,   583,   584,   588,   594,   564,   585,   567,
     568,   596,   598,   603,   605,   617,   629,   624,   633,   636,
     630,   631,   635,   638,   641,   640,   649,   647,   651,   652,
     659,   661,   654,   660,   662,   665,   666,   667,   668,   669,
     677,   682,   681,   684,   688,   694,   693,   696,   698,   715,
     699,   704,   709,   719,   730,   710,   711,   712,   740,   713,
     732,   717,   722,   761,   723,   725,   729,   735,   733,   736,
     670,   807,   743,   815,   828,   737,   742,   747,   748,   749,
     750,   752,   751,   753,   759,   839,   854,   623,   415,   781,
     766,   779,   776,   792,   369,   783,   786,   787,   765,   788,
     794,   800,   789,   796,   801,   802,   809,   824,   810,   817,
     820,   671,   821,   797,   728,   818,   823,   370,   825,   632,
     836,   829,   826,   827,   832,   831,   838,   841,   842,   847,
     845,   850,   853,   855,   856,   216,   218,   812,   860,   371,
     372,     0,   417,     0,   420,   226,     0,   373,     0,     0,
       0,   374,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   623,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   702,    87,    88,    89,    90,    91,    92,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,   107,   108,   109,   110,   111,   112,   113,
     114,   115,   116,   117,   118,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   180,   181,   182,   183,
     184,   185,   186,   187,   188,   189,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,    20,    21,
     212,   227,    61,     0,   213,   229,   264,    87,    88,    89,
      90,    91,    92,    93,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   124,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   174,   175,   176,   177,   178,   179,
     180,   181,   182,   183,   184,   185,   186,   187,   188,   189,
     190,   191,   192,   193,   194,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,    20,    21,   212,   227,    61,   228,   213,   229,
      87,    88,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,    20,    21,   212,     0,    61,
       0,   213
};

static const yytype_int16 yycheck[] =
{
      18,   513,    19,   541,   631,   598,    38,   619,   635,    83,
      84,   663,   664,   225,   552,   101,   102,    23,     0,    42,
      43,    38,   130,   235,   236,   128,   129,   135,    60,   131,
      62,    54,   544,   136,   661,   130,    54,   128,   129,   131,
     135,   130,   133,    60,   656,   697,   135,   133,   130,   130,
     128,   129,   134,   265,   681,   133,   649,   128,   129,   133,
     131,   132,   128,   129,   716,   130,   693,   605,   130,   134,
     131,   133,   724,   685,   131,   130,   130,   704,   133,   133,
     130,   130,   130,   133,   133,   712,   713,   128,   129,   131,
     702,    19,    20,    21,    22,   722,    24,    25,    26,    27,
      28,   130,   640,   130,   133,   131,   133,   131,   735,   128,
     129,     3,     4,     5,     6,     7,     8,     9,    10,    11,
      12,    13,   128,   129,    16,    17,   131,   739,   780,   741,
     782,   130,   759,   130,   133,   131,   133,   730,    30,   128,
     129,   113,   114,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,   131,   781,   130,   128,   129,   133,   130,
     698,   133,   133,   130,   130,   130,   133,   794,   133,   130,
     130,   130,   133,   133,   133,   130,   130,   130,   133,   107,
     133,   130,   130,   130,   133,   133,   133,   130,   128,   129,
     133,   128,   129,    85,   104,   105,   106,   824,   128,   129,
     128,   129,   131,   220,   831,   133,   744,    14,    15,   226,
     131,   838,    42,    43,    42,    43,    59,    60,   845,   130,
     112,    20,    21,    42,    43,    42,    43,    26,   133,   134,
     133,   134,    31,    32,    33,    34,   128,   129,   133,   134,
      39,   130,    41,    17,    18,    44,    45,    46,    47,    48,
      49,    50,    51,   133,   134,   132,    55,    56,    57,    58,
     133,   134,    61,    62,   133,   134,   133,   134,   132,    68,
      69,   133,   134,    63,    64,    74,    75,    76,    77,   132,
      79,    80,    81,    82,   128,   129,   133,   134,   133,   134,
     132,   132,   131,   131,    93,    94,   131,   131,    97,    98,
     131,   100,    32,    33,   103,   131,   131,   131,   131,   108,
     109,   110,   111,   131,    44,    45,    46,   131,   131,    49,
     132,    51,   131,   131,    35,   131,   131,   126,   127,   128,
     129,   132,   132,   131,   133,   131,   131,   131,    68,   131,
     131,   128,   131,   131,   856,    75,   131,   131,   131,    79,
     131,   131,   131,   130,   132,   131,    86,    87,    88,    89,
      90,    91,    92,   131,   130,   132,   131,   130,   132,    99,
     132,   132,   132,   103,   131,   131,   131,   131,   131,   131,
     131,   131,   131,   131,   131,   131,   131,   130,   132,   131,
     131,    63,   132,   132,   130,   125,   130,   130,   128,   129,
     131,   130,   130,   133,   130,   130,   130,   425,   426,   131,
     131,   131,   131,   130,   130,   130,    70,   130,   132,    43,
     130,   130,   130,   130,   130,   130,   130,   130,   130,   130,
     130,   130,    96,    36,   132,   132,   132,   132,   132,   130,
     130,   130,   130,   130,   130,   130,   130,   130,   466,   130,
     130,   130,   130,   130,   130,    40,   131,   475,   132,   477,
     478,   131,    71,   130,   132,    78,   132,   130,    29,    37,
     132,   132,   132,   131,   130,   132,    72,   132,   130,    52,
     130,   132,   135,   131,    20,   130,   135,   130,   130,    96,
     131,    38,   132,   130,   132,    53,   132,   130,   132,    65,
     132,   132,   130,   130,    73,   135,   135,   132,    95,   132,
     136,   133,   132,    52,   133,   132,   132,   132,   130,   133,
      64,    67,   130,    66,    52,   136,   136,   133,   133,   130,
     130,   130,   136,   130,   132,    53,    53,   554,   265,   132,
     135,   133,   136,   132,   236,   136,   136,   135,   725,   135,
     132,   132,   136,   133,   132,   132,   130,   132,   130,   135,
     130,   630,   133,   765,   688,   800,   133,   236,   133,   579,
     130,   133,   136,   136,   133,   132,   132,   130,   133,   130,
     132,   130,   136,   133,   132,    60,    60,   792,   133,   236,
     236,    -1,   265,    -1,   265,   213,    -1,   236,    -1,    -1,
      -1,   236,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   632,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   660,     3,     4,     5,     6,     7,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,    47,    48,    49,
      50,    51,    52,    53,    54,    55,    56,    57,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    71,    72,    73,    74,    75,    76,    77,    78,    79,
      80,    81,    82,    83,    84,    85,    86,    87,    88,    89,
      90,    91,    92,    93,    94,    95,    96,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,   107,   108,   109,
     110,   111,   112,   113,   114,   115,   116,   117,   118,   119,
     120,   121,   122,   123,   124,   125,   126,   127,   128,   129,
     130,   131,   132,    -1,   134,   135,   136,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
       3,     4,     5,     6,     7,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    46,    47,    48,    49,    50,    51,    52,
      53,    54,    55,    56,    57,    58,    59,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    72,
      73,    74,    75,    76,    77,    78,    79,    80,    81,    82,
      83,    84,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    95,    96,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,   108,   109,   110,   111,   112,
     113,   114,   115,   116,   117,   118,   119,   120,   121,   122,
     123,   124,   125,   126,   127,   128,   129,   130,    -1,   132,
      -1,   134
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   138,   139,     0,     3,     4,     5,     6,     7,     8,
       9,    10,    11,    12,    13,    16,    17,    30,    85,   112,
     128,   129,   140,   141,   142,   143,   144,   145,   146,   148,
     149,   150,   151,   152,   153,   154,   155,   171,   261,   268,
     276,   292,   131,   131,   131,   131,   131,   131,   131,   131,
     131,   131,   131,   131,   156,   128,   129,   158,   158,   261,
     131,   132,   261,   269,   128,   129,   128,   129,   130,   130,
     130,   130,   128,   129,   130,   128,   129,   128,   129,    14,
      15,   147,   130,   158,   172,   293,   132,     3,     4,     5,
       6,     7,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    57,    58,    59,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    83,    84,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   130,   134,   261,   269,   272,   273,   274,   275,
     270,   269,   157,   132,   132,   277,   270,   131,   133,   135,
     269,   271,   272,   274,   132,   173,   294,   113,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   133,
     268,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,   288,   289,   290,   136,   159,    20,    21,    26,    31,
      32,    33,    34,    39,    41,    44,    45,    46,    47,    48,
      49,    50,    51,    55,    56,    57,    58,    61,    62,    68,
      69,    74,    75,    76,    77,    79,    80,    81,    82,    93,
      94,    97,    98,   100,   103,   108,   109,   110,   111,   126,
     127,   133,   162,   164,   168,   174,   175,   176,   177,   183,
     184,   187,   188,   189,   190,   191,   193,   195,   196,   197,
     203,   205,   206,   215,   219,   221,   234,   235,   236,   237,
     239,   243,   245,   246,   248,   251,   259,   262,   263,   264,
     265,   266,   267,   268,    32,    33,    49,    68,    79,    86,
      87,    88,    89,    90,    91,    92,    99,   125,   133,   187,
     189,   190,   197,   235,   259,   268,   295,   296,   297,   298,
     299,   300,   301,   302,   303,   305,   306,   307,   308,   310,
     311,   317,   323,   131,   131,   131,   131,   131,   131,   131,
     131,   131,   131,   131,   132,    19,    22,    24,    25,    27,
      28,   107,   133,   160,   161,   162,   163,   164,   166,   167,
     168,   169,   170,   268,   131,   131,   131,   131,   131,   132,
     131,    42,    43,   185,   131,   131,   131,   131,   131,   131,
     131,   198,   131,   131,   131,   131,   131,   132,   131,   132,
     131,   131,   132,   238,   131,    42,    43,   247,   249,   132,
     132,   216,   240,   244,   132,   132,   131,   131,   131,   131,
     131,   131,   131,   131,   131,   131,   131,   131,   131,   132,
     131,   131,   132,   318,   312,   132,   130,   130,   130,   130,
     130,   130,   130,   130,   130,   130,   130,   291,   131,   131,
     131,   131,   131,   130,    23,   158,   165,   158,   130,   130,
      35,   178,   130,   132,   130,   130,   130,   130,   130,   130,
     130,    42,    43,    54,   199,   130,   130,   130,    59,    60,
     204,   130,    63,   207,   128,   220,    70,   224,   130,   130,
     186,   132,   130,   134,   132,    42,    43,   250,   252,   194,
     132,   132,   132,   192,   260,   158,   130,   130,   130,   130,
     130,   130,   130,   130,   158,   130,   134,   158,   158,   304,
     130,   130,   309,    42,    43,   322,    43,    96,   133,   134,
     130,   130,   130,   130,   130,   132,    36,   180,    40,   186,
     104,   105,   106,   200,   131,   208,   131,   225,    71,   226,
     133,   134,   178,   130,   186,   132,    83,    84,   133,   253,
     254,   256,   133,   134,    17,    18,   217,    78,   241,   178,
     133,   134,   133,   261,   130,   133,   134,   133,   134,   132,
     132,   132,   260,    29,   179,   132,    37,   181,   131,   133,
     132,   130,   128,   129,   133,   209,   211,   132,   225,    72,
     227,   130,    52,   201,   135,   133,   178,   255,   257,   130,
     131,   132,    20,   242,   201,   130,   135,   130,   130,    96,
      64,   207,   212,   313,   314,   179,   136,   131,   130,   133,
     179,   132,    38,   182,   130,   178,   210,   228,   132,   225,
     230,   130,   135,   132,    53,   202,   130,   201,   132,   132,
     130,   135,   158,   179,   132,   202,   202,   130,   135,   130,
     135,   135,   132,   132,   315,    65,   213,   133,   133,   130,
     133,   179,   132,   133,   201,   132,   130,   133,   228,   132,
      73,   222,   136,   130,   179,   132,   133,   136,   202,   178,
      95,   258,   136,   130,   201,   133,   179,   133,   133,   130,
     130,   136,   130,   130,   179,   179,   128,   129,   316,   132,
     202,    52,   133,   179,   202,   212,   135,   133,   229,   225,
     101,   102,   133,   223,   231,   233,   136,   133,   179,   133,
     201,   132,   201,   136,   178,   133,   136,   135,   135,   136,
     133,   133,   132,   179,   132,   133,   133,   213,   130,   133,
     132,   132,   132,   133,   202,   179,   202,    67,   218,   130,
     130,   319,   314,   133,   179,    66,   214,   135,   229,   232,
     130,   133,   133,   133,   132,   133,   136,   136,    52,   133,
     133,   132,   133,   133,   133,   134,   130,   179,   132,    53,
     179,   130,   133,   133,   179,   132,   133,   130,   133,   179,
     130,   320,   133,   136,    53,   133,   132,   186,   133,   321,
     133
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   137,   138,   139,   139,   140,   140,   140,   140,   140,
     140,   141,   141,   141,   141,   141,   141,   141,   141,   141,
     141,   141,   141,   142,   142,   143,   144,   145,   146,   147,
     147,   148,   149,   149,   150,   151,   151,   152,   153,   153,
     154,   154,   156,   157,   155,   158,   158,   159,   159,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   161,   162,
     163,   163,   163,   164,   165,   165,   166,   167,   168,   169,
     170,   172,   171,   173,   173,   174,   174,   174,   174,   174,
     174,   174,   174,   174,   174,   174,   174,   174,   174,   174,
     174,   174,   174,   174,   174,   174,   174,   174,   174,   174,
     174,   174,   174,   174,   174,   174,   174,   174,   174,   175,
     176,   177,   178,   179,   179,   180,   181,   182,   183,   184,
     185,   185,   186,   186,   186,   187,   188,   188,   188,   189,
     190,   191,   192,   192,   192,   193,   194,   194,   194,   195,
     196,   196,   196,   198,   197,   199,   199,   199,   199,   200,
     200,   200,   200,   201,   202,   203,   203,   203,   203,   204,
     204,   205,   206,   207,   208,   208,   210,   209,   211,   211,
     212,   213,   214,   216,   215,   217,   217,   218,   219,   220,
     221,   222,   222,   223,   223,   224,   225,   225,   226,   227,
     228,   228,   228,   229,   229,   229,   230,   230,   231,   232,
     232,   233,   234,   234,   234,   234,   234,   234,   235,   236,
     238,   237,   240,   239,   241,   242,   244,   243,   245,   245,
     246,   247,   247,   247,   249,   248,   250,   250,   250,   251,
     252,   252,   253,   253,   255,   254,   257,   256,   258,   259,
     260,   260,   261,   261,   262,   263,   264,   265,   266,   267,
     268,   268,   268,   269,   270,   270,   271,   271,   271,   271,
     271,   272,   273,   273,   273,   274,   274,   274,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   276,   277,   277,   278,   278,   278,   278,
     278,   278,   278,   278,   278,   278,   278,   278,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,   288,   289,
     290,   291,   291,   293,   292,   294,   294,   295,   295,   295,
     295,   295,   295,   295,   295,   295,   295,   295,   295,   296,
     297,   298,   299,   300,   301,   301,   302,   302,   302,   302,
     303,   304,   304,   305,   305,   305,   305,   306,   307,   308,
     309,   309,   310,   310,   310,   310,   312,   311,   313,   313,
     314,   315,   315,   316,   316,   318,   319,   320,   321,   317,
     322,   322,   322,   323
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     2,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     3,     3,     3,     3,     3,     1,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     0,     0,     7,     1,     1,     2,     0,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     3,
       1,     1,     1,     3,     1,     1,     3,     3,     3,     6,
       3,     0,     6,     2,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     7,     4,     2,     0,     4,     4,     4,     6,     5,
       1,     1,     6,     5,     0,     3,     1,     1,     1,     3,
       3,     4,     8,     6,     0,     4,     6,     5,     0,     3,
       3,     3,     3,     0,     9,     1,     1,     1,     0,     1,
       1,     1,     0,     4,     4,     3,     3,     3,     3,     1,
       1,     3,     5,     3,     2,     0,     0,     7,     1,     1,
       4,     4,     4,     0,    10,     1,     1,     4,     3,     1,
       8,     2,     0,     1,     1,     5,     1,     0,     5,     5,
       3,     2,     0,     3,     2,     0,     6,     0,     4,     6,
       0,     5,     3,     1,     1,     1,     1,     1,     3,     4,
       0,     7,     0,     7,     4,     4,     0,     7,     3,     7,
       5,     1,     1,     0,     0,     8,     1,     1,     0,     4,
       2,     0,     1,     1,     0,     7,     0,     7,     4,     4,
       2,     0,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     2,     3,     3,     2,     0,     1,     1,     1,     1,
       1,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     5,     2,     0,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       4,     4,     0,     0,     6,     2,     0,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     7,     1,     1,     1,     1,
       4,     8,     0,     1,     1,     1,     1,     3,     3,     4,
       6,     0,     1,     1,     1,     3,     0,     6,     1,     2,
       3,     5,     0,     1,     1,     0,     0,     0,     0,    20,
       1,     1,     0,    15
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = ITF_EMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == ITF_EMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (&yylloc, YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use ITF_error or ITF_UNDEF. */
#define YYERRCODE ITF_UNDEF

/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)                                \
    do                                                                  \
      if (N)                                                            \
        {                                                               \
          (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;        \
          (Current).first_column = YYRHSLOC (Rhs, 1).first_column;      \
          (Current).last_line    = YYRHSLOC (Rhs, N).last_line;         \
          (Current).last_column  = YYRHSLOC (Rhs, N).last_column;       \
        }                                                               \
      else                                                              \
        {                                                               \
          (Current).first_line   = (Current).last_line   =              \
            YYRHSLOC (Rhs, 0).last_line;                                \
          (Current).first_column = (Current).last_column =              \
            YYRHSLOC (Rhs, 0).last_column;                              \
        }                                                               \
    while (0)
#endif

#define YYRHSLOC(Rhs, K) ((Rhs)[K])


/* Enable debugging if requested.  */
#if ITF_DEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)


/* YYLOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

# ifndef YYLOCATION_PRINT

#  if defined YY_LOCATION_PRINT

   /* Temporary convenience wrapper in case some people defined the
      undocumented and private YY_LOCATION_PRINT macros.  */
#   define YYLOCATION_PRINT(File, Loc)  YY_LOCATION_PRINT(File, *(Loc))

#  elif defined ITF_LTYPE_IS_TRIVIAL && ITF_LTYPE_IS_TRIVIAL

/* Print *YYLOCP on YYO.  Private, do not rely on its existence. */

YY_ATTRIBUTE_UNUSED
static int
yy_location_print_ (FILE *yyo, YYLTYPE const * const yylocp)
{
  int res = 0;
  int end_col = 0 != yylocp->last_column ? yylocp->last_column - 1 : 0;
  if (0 <= yylocp->first_line)
    {
      res += YYFPRINTF (yyo, "%d", yylocp->first_line);
      if (0 <= yylocp->first_column)
        res += YYFPRINTF (yyo, ".%d", yylocp->first_column);
    }
  if (0 <= yylocp->last_line)
    {
      if (yylocp->first_line < yylocp->last_line)
        {
          res += YYFPRINTF (yyo, "-%d", yylocp->last_line);
          if (0 <= end_col)
            res += YYFPRINTF (yyo, ".%d", end_col);
        }
      else if (0 <= end_col && yylocp->first_column < end_col)
        res += YYFPRINTF (yyo, "-%d", end_col);
    }
  return res;
}

#   define YYLOCATION_PRINT  yy_location_print_

    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT(File, Loc)  YYLOCATION_PRINT(File, &(Loc))

#  else

#   define YYLOCATION_PRINT(File, Loc) ((void) 0)
    /* Temporary convenience wrapper in case some people defined the
       undocumented and private YY_LOCATION_PRINT macros.  */
#   define YY_LOCATION_PRINT  YYLOCATION_PRINT

#  endif
# endif /* !defined YYLOCATION_PRINT */


# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value, Location); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  YY_USE (yylocationp);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep, YYLTYPE const * const yylocationp)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  YYLOCATION_PRINT (yyo, yylocationp);
  YYFPRINTF (yyo, ": ");
  yy_symbol_value_print (yyo, yykind, yyvaluep, yylocationp);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp, YYLTYPE *yylsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)],
                       &(yylsp[(yyi + 1) - (yynrhs)]));
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, yylsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !ITF_DEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !ITF_DEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep, YYLTYPE *yylocationp)
{
  YY_USE (yyvaluep);
  YY_USE (yylocationp);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}






/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
/* Lookahead token kind.  */
int yychar;


/* The semantic value of the lookahead symbol.  */
/* Default value used for initialization, for pacifying older GCCs
   or non-GCC compilers.  */
YY_INITIAL_VALUE (static YYSTYPE yyval_default;)
YYSTYPE yylval YY_INITIAL_VALUE (= yyval_default);

/* Location data for the lookahead symbol.  */
static YYLTYPE yyloc_default
# if defined ITF_LTYPE_IS_TRIVIAL && ITF_LTYPE_IS_TRIVIAL
  = { 1, 1, 1, 1 }
# endif
;
YYLTYPE yylloc = yyloc_default;

    /* Number of syntax errors so far.  */
    int yynerrs = 0;

    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    /* The location stack: array, bottom, top.  */
    YYLTYPE yylsa[YYINITDEPTH];
    YYLTYPE *yyls = yylsa;
    YYLTYPE *yylsp = yyls;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;
  YYLTYPE yyloc;

  /* The locations where the error started and ended.  */
  YYLTYPE yyerror_range[3];



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N), yylsp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = ITF_EMPTY; /* Cause a token to be read.  */

  yylsp[0] = yylloc;
  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;
        YYLTYPE *yyls1 = yyls;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yyls1, yysize * YYSIZEOF (*yylsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
        yyls = yyls1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
        YYSTACK_RELOCATE (yyls_alloc, yyls);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;
      yylsp = yyls + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == ITF_EMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex (&yylval, &yylloc);
    }

  if (yychar <= ITF_EOF)
    {
      yychar = ITF_EOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == ITF_error)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = ITF_UNDEF;
      yytoken = YYSYMBOL_YYerror;
      yyerror_range[1] = yylloc;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END
  *++yylsp = yylloc;

  /* Discard the shifted token.  */
  yychar = ITF_EMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];

  /* Default location. */
  YYLLOC_DEFAULT (yyloc, (yylsp - yylen), yylen);
  yyerror_range[1] = yyloc;
  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 6: /* itf_statement: dielectric  */
#line 138 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->dielectric_cb, itfCallBackType::kDielectricCbType, &itfData->dielectric);
    itfData->dielectric.clear();
  }
#line 2308 "generated/itf_parser.cpp"
    break;

  case 7: /* itf_statement: conductor  */
#line 143 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->conductor_cb, itfCallBackType::kConductorCbType, &itfData->conductor);
    itfData->conductor.clear();
  }
#line 2317 "generated/itf_parser.cpp"
    break;

  case 9: /* itf_statement: via  */
#line 149 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->via_cb, itfCallBackType::kViaCbType, &itfData->via);
    itfData->via.clear();
  }
#line 2326 "generated/itf_parser.cpp"
    break;

  case 11: /* file_optional: tech  */
#line 158 "core/parser/itf/itf_parser.yy"
  {
    InvokeStringCallback(itfCallbacks->technology_cb, itfCallBackType::kTechnologyCbType, itfData->process_name);
  }
#line 2334 "generated/itf_parser.cpp"
    break;

  case 12: /* file_optional: global_temperature  */
#line 162 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->global_temperature_cb, itfCallBackType::kGlobalTemperatureCbType, itfData->global_temperature);
  }
#line 2342 "generated/itf_parser.cpp"
    break;

  case 13: /* file_optional: background_er  */
#line 166 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->background_er_cb, itfCallBackType::kBackgroundErCbType, itfData->background_er);
  }
#line 2350 "generated/itf_parser.cpp"
    break;

  case 14: /* file_optional: half_node_scale_factor  */
#line 170 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->half_node_scale_factor_cb, itfCallBackType::kHalfNodeScaleFactorCbType, itfData->half_node_scale_factor);
  }
#line 2358 "generated/itf_parser.cpp"
    break;

  case 15: /* file_optional: use_si_density  */
#line 174 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->use_si_density_cb, itfCallBackType::kUseSiDensityCbType, itfData->use_si_density);
  }
#line 2366 "generated/itf_parser.cpp"
    break;

  case 16: /* file_optional: drop_factor_lateral_spacing  */
#line 178 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->drop_factor_lateral_spacing_cb, itfCallBackType::kDropFactorLateralSpacingCbType, itfData->drop_factor_lateral_spacing);
  }
#line 2374 "generated/itf_parser.cpp"
    break;

  case 17: /* file_optional: process_foundry  */
#line 182 "core/parser/itf/itf_parser.yy"
  {
    InvokeStringCallback(itfCallbacks->process_foundry_cb, itfCallBackType::kProcessFoundryCbType, itfData->process_foundry);
  }
#line 2382 "generated/itf_parser.cpp"
    break;

  case 18: /* file_optional: process_node  */
#line 186 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->process_node_cb, itfCallBackType::kProcessNodeCbType, itfData->process_node);
  }
#line 2390 "generated/itf_parser.cpp"
    break;

  case 19: /* file_optional: process_type  */
#line 190 "core/parser/itf/itf_parser.yy"
  {
    InvokeStringCallback(itfCallbacks->process_type_cb, itfCallBackType::kProcessTypeCbType, itfData->process_type);
  }
#line 2398 "generated/itf_parser.cpp"
    break;

  case 20: /* file_optional: process_version  */
#line 194 "core/parser/itf/itf_parser.yy"
  {
    InvokeCallback(itfCallbacks->process_version_cb, itfCallBackType::kProcessVersionCbType, itfData->process_version);
  }
#line 2406 "generated/itf_parser.cpp"
    break;

  case 21: /* file_optional: process_corner  */
#line 198 "core/parser/itf/itf_parser.yy"
  {
    InvokeStringCallback(itfCallbacks->process_corner_cb, itfCallBackType::kProcessCornerCbType, itfData->process_corner);
  }
#line 2414 "generated/itf_parser.cpp"
    break;

  case 22: /* file_optional: reference_direction  */
#line 202 "core/parser/itf/itf_parser.yy"
  {
    InvokeStringCallback(itfCallbacks->reference_direction_cb, itfCallBackType::kReferenceDirectionCbType, itfData->reference_direction);
  }
#line 2422 "generated/itf_parser.cpp"
    break;

  case 23: /* tech: K_TECHNOLOGY '=' PROCESS_NAME  */
#line 209 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_name = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2430 "generated/itf_parser.cpp"
    break;

  case 24: /* tech: K_TECHNOLOGY '=' KEYWORD  */
#line 213 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_name = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2438 "generated/itf_parser.cpp"
    break;

  case 25: /* global_temperature: K_GLOBAL_TEMPERATURE '=' NUMBER  */
#line 220 "core/parser/itf/itf_parser.yy"
  {
    itfData->has_global_temperature = 1;
    itfData->global_temperature = (yyvsp[0].dval);
  }
#line 2447 "generated/itf_parser.cpp"
    break;

  case 26: /* background_er: K_BACKGROUND_ER '=' NUMBER  */
#line 228 "core/parser/itf/itf_parser.yy"
  {
    itfData->has_background_er = 1;
    itfData->background_er = (yyvsp[0].dval);
  }
#line 2456 "generated/itf_parser.cpp"
    break;

  case 27: /* half_node_scale_factor: K_HALF_NODE_SCALE_FACTOR '=' NUMBER  */
#line 236 "core/parser/itf/itf_parser.yy"
  {
    itfData->has_half_node_scale_factor = 1;
    itfData->half_node_scale_factor = (yyvsp[0].dval);
  }
#line 2465 "generated/itf_parser.cpp"
    break;

  case 28: /* use_si_density: K_USE_SI_DENSITY '=' use_si_density_value  */
#line 244 "core/parser/itf/itf_parser.yy"
  {
    itfData->has_use_si_density = 1;
  }
#line 2473 "generated/itf_parser.cpp"
    break;

  case 29: /* use_si_density_value: K_YES  */
#line 250 "core/parser/itf/itf_parser.yy"
        { itfData->use_si_density = 1; }
#line 2479 "generated/itf_parser.cpp"
    break;

  case 30: /* use_si_density_value: K_NO  */
#line 251 "core/parser/itf/itf_parser.yy"
        { itfData->use_si_density = 0; }
#line 2485 "generated/itf_parser.cpp"
    break;

  case 31: /* drop_factor_lateral_spacing: K_DROP_FACTOR_LATERAL_SPACING '=' NUMBER  */
#line 256 "core/parser/itf/itf_parser.yy"
  {
    itfData->has_drop_factor_lateral_spacing = 1;
    itfData->drop_factor_lateral_spacing = (yyvsp[0].dval);
  }
#line 2494 "generated/itf_parser.cpp"
    break;

  case 32: /* process_foundry: K_PROCESS_FOUNDRY '=' KEYWORD  */
#line 264 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_foundry = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2502 "generated/itf_parser.cpp"
    break;

  case 33: /* process_foundry: K_PROCESS_FOUNDRY '=' PROCESS_NAME  */
#line 268 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_foundry = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2510 "generated/itf_parser.cpp"
    break;

  case 34: /* process_node: K_PROCESS_NODE '=' NUMBER  */
#line 275 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_node = (yyvsp[0].dval);
  }
#line 2518 "generated/itf_parser.cpp"
    break;

  case 35: /* process_type: K_PROCESS_TYPE '=' KEYWORD  */
#line 282 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_type = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2526 "generated/itf_parser.cpp"
    break;

  case 36: /* process_type: K_PROCESS_TYPE '=' PROCESS_NAME  */
#line 286 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_type = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2534 "generated/itf_parser.cpp"
    break;

  case 37: /* process_version: K_PROCESS_VERSION '=' NUMBER  */
#line 293 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_version = (yyvsp[0].dval);
  }
#line 2542 "generated/itf_parser.cpp"
    break;

  case 38: /* process_corner: K_PROCESS_CORNER '=' KEYWORD  */
#line 300 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_corner = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2550 "generated/itf_parser.cpp"
    break;

  case 39: /* process_corner: K_PROCESS_CORNER '=' PROCESS_NAME  */
#line 304 "core/parser/itf/itf_parser.yy"
  {
    itfData->process_corner = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2558 "generated/itf_parser.cpp"
    break;

  case 40: /* reference_direction: K_REFERENCE_DIRECTION '=' KEYWORD  */
#line 311 "core/parser/itf/itf_parser.yy"
  {
    itfData->reference_direction = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2566 "generated/itf_parser.cpp"
    break;

  case 41: /* reference_direction: K_REFERENCE_DIRECTION '=' PROCESS_NAME  */
#line 315 "core/parser/itf/itf_parser.yy"
  {
    itfData->reference_direction = (yyvsp[0].string) ? (yyvsp[0].string) : "";
  }
#line 2574 "generated/itf_parser.cpp"
    break;

  case 42: /* $@1: %empty  */
#line 322 "core/parser/itf/itf_parser.yy"
  {
    v_flag_dielectric = 1;
  }
#line 2582 "generated/itf_parser.cpp"
    break;

  case 43: /* $@2: %empty  */
#line 326 "core/parser/itf/itf_parser.yy"
  {
    itfData->dielectric.set_dielectric_name(v_layer_name.c_str());
  }
#line 2590 "generated/itf_parser.cpp"
    break;

  case 44: /* dielectric: K_DIELECTRIC $@1 layer_name $@2 '{' dielectric_properties '}'  */
#line 332 "core/parser/itf/itf_parser.yy"
  {
    v_flag_dielectric = 0;
  }
#line 2598 "generated/itf_parser.cpp"
    break;

  case 45: /* layer_name: KEYWORD  */
#line 338 "core/parser/itf/itf_parser.yy"
          { v_layer_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 2604 "generated/itf_parser.cpp"
    break;

  case 46: /* layer_name: PROCESS_NAME  */
#line 339 "core/parser/itf/itf_parser.yy"
               { v_layer_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 2610 "generated/itf_parser.cpp"
    break;

  case 50: /* dielectric_property: thickness  */
#line 349 "core/parser/itf/itf_parser.yy"
                        { itfData->dielectric.set_thickness(v_thickness); }
#line 2616 "generated/itf_parser.cpp"
    break;

  case 52: /* dielectric_property: associated_conductor  */
#line 352 "core/parser/itf/itf_parser.yy"
  {
    itfData->dielectric.set_associated_conductor(v_layer_name.c_str());
  }
#line 2624 "generated/itf_parser.cpp"
    break;

  case 54: /* dielectric_property: K_IS_CONFORMAL  */
#line 357 "core/parser/itf/itf_parser.yy"
  {
    itfData->dielectric.set_conformal();
  }
#line 2632 "generated/itf_parser.cpp"
    break;

  case 55: /* dielectric_property: K_MEASURED_FROM_CONDUCTOR  */
#line 361 "core/parser/itf/itf_parser.yy"
  {
    itfData->dielectric.set_measured_from_conductor();
  }
#line 2640 "generated/itf_parser.cpp"
    break;

  case 58: /* er: K_ER '=' NUMBER  */
#line 370 "core/parser/itf/itf_parser.yy"
  { itfData->dielectric.set_er((yyvsp[0].dval)); }
#line 2646 "generated/itf_parser.cpp"
    break;

  case 59: /* thickness: K_THICKNESS '=' NUMBER  */
#line 375 "core/parser/itf/itf_parser.yy"
  { v_thickness = (yyvsp[0].dval); }
#line 2652 "generated/itf_parser.cpp"
    break;

  case 60: /* diel_measured_from: measured_from  */
#line 379 "core/parser/itf/itf_parser.yy"
                { itfData->dielectric.set_measured_from(v_measured_from.c_str()); }
#line 2658 "generated/itf_parser.cpp"
    break;

  case 61: /* diel_measured_from: sw_t  */
#line 380 "core/parser/itf/itf_parser.yy"
                { itfData->dielectric.set_sw_t(v_sw_t); }
#line 2664 "generated/itf_parser.cpp"
    break;

  case 62: /* diel_measured_from: tw_t  */
#line 381 "core/parser/itf/itf_parser.yy"
                { itfData->dielectric.set_tw_t(v_tw_t); }
#line 2670 "generated/itf_parser.cpp"
    break;

  case 64: /* measured_from_value: layer_name  */
#line 389 "core/parser/itf/itf_parser.yy"
                { v_measured_from = v_layer_name; }
#line 2676 "generated/itf_parser.cpp"
    break;

  case 65: /* measured_from_value: K_TOP_OF_CHIP  */
#line 390 "core/parser/itf/itf_parser.yy"
                { v_measured_from = "TOP_OF_CHIP"; }
#line 2682 "generated/itf_parser.cpp"
    break;

  case 66: /* sw_t: K_SW_T '=' NUMBER  */
#line 394 "core/parser/itf/itf_parser.yy"
                    { v_sw_t = (yyvsp[0].dval); }
#line 2688 "generated/itf_parser.cpp"
    break;

  case 67: /* tw_t: K_TW_T '=' NUMBER  */
#line 398 "core/parser/itf/itf_parser.yy"
                    { v_tw_t = (yyvsp[0].dval); }
#line 2694 "generated/itf_parser.cpp"
    break;

  case 69: /* damage: K_DAMAGE_THICKNESS '=' NUMBER K_DAMAGE_ER '=' NUMBER  */
#line 408 "core/parser/itf/itf_parser.yy"
  {
    itfData->dielectric.set_damage_thickness((yyvsp[-3].dval));
    itfData->dielectric.set_damage_er((yyvsp[0].dval));
  }
#line 2703 "generated/itf_parser.cpp"
    break;

  case 70: /* bw_t: K_BW_T '=' NUMBER  */
#line 416 "core/parser/itf/itf_parser.yy"
  {

  }
#line 2711 "generated/itf_parser.cpp"
    break;

  case 71: /* $@3: %empty  */
#line 423 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_conductor_name(v_layer_name.c_str());
  }
#line 2719 "generated/itf_parser.cpp"
    break;

  case 77: /* conductor_property: thickness  */
#line 439 "core/parser/itf/itf_parser.yy"
            { itfData->conductor.set_thickness(v_thickness); }
#line 2725 "generated/itf_parser.cpp"
    break;

  case 81: /* conductor_property: t0  */
#line 443 "core/parser/itf/itf_parser.yy"
     { itfData->conductor.set_t0(v_t0); }
#line 2731 "generated/itf_parser.cpp"
    break;

  case 86: /* conductor_property: etch_vs_width_and_spacing  */
#line 449 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.add_etch_vws(v_etch_effect_type.c_str(), v_lut);
    v_etch_effect_type.clear();
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 2742 "generated/itf_parser.cpp"
    break;

  case 91: /* conductor_property: K_IS_PLANAR  */
#line 459 "core/parser/itf/itf_parser.yy"
              { itfData->conductor.set_planar(); }
#line 2748 "generated/itf_parser.cpp"
    break;

  case 93: /* conductor_property: measured_from  */
#line 461 "core/parser/itf/itf_parser.yy"
                { itfData->conductor.set_measured_from(v_measured_from.c_str()); }
#line 2754 "generated/itf_parser.cpp"
    break;

  case 101: /* conductor_property: associated_conductor  */
#line 469 "core/parser/itf/itf_parser.yy"
                       { }
#line 2760 "generated/itf_parser.cpp"
    break;

  case 109: /* wmin: K_WMIN '=' NUMBER  */
#line 481 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_wmin((yyvsp[0].dval));
  }
#line 2768 "generated/itf_parser.cpp"
    break;

  case 110: /* smin: K_SMIN '=' NUMBER  */
#line 488 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_smin((yyvsp[0].dval));
  }
#line 2776 "generated/itf_parser.cpp"
    break;

  case 112: /* spacings: K_SPACINGS '{' float_list '}'  */
#line 504 "core/parser/itf/itf_parser.yy"
  {
    if (v_is_lut_working) {
      v_lut.set_data_list<float>("SPACINGS", v_float_list);
    } else {
      itfData->conductor.set_air_gap_spacings(v_float_list);
    }
    v_float_list.clear();
  }
#line 2789 "generated/itf_parser.cpp"
    break;

  case 113: /* float_list: float_list NUMBER  */
#line 516 "core/parser/itf/itf_parser.yy"
  {
    v_float_list.push_back((yyvsp[0].dval));
  }
#line 2797 "generated/itf_parser.cpp"
    break;

  case 115: /* air_gap_widths: K_AIR_GAP_WIDTHS '{' float_list '}'  */
#line 524 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_air_gap_widths(v_float_list);
    v_float_list.clear();
  }
#line 2806 "generated/itf_parser.cpp"
    break;

  case 116: /* air_gap_thicknesses: K_AIR_GAP_THICKNESSES '{' float_list '}'  */
#line 532 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_air_gap_thicknesses(v_float_list);
    v_float_list.clear();
  }
#line 2815 "generated/itf_parser.cpp"
    break;

  case 117: /* air_gap_bottom_heights: K_AIR_GAP_BOTTOM_HEIGHTS '{' float_list '}'  */
#line 540 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_air_gap_bottom_heights(v_float_list);
    v_float_list.clear();
  }
#line 2824 "generated/itf_parser.cpp"
    break;

  case 118: /* bottom_dielectric_property: K_BOTTOM_DIELECTRIC_THICKNESS '=' NUMBER K_BOTTOM_DIELECTRIC_ER '=' NUMBER  */
#line 549 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_bottom_dielectric_thickness((yyvsp[-3].dval));
    itfData->conductor.set_bottom_dielectric_er((yyvsp[0].dval));
  }
#line 2833 "generated/itf_parser.cpp"
    break;

  case 119: /* bottom_thickness_vs_si_width: K_BOTTOM_THICKNESS_VS_SI_WIDTH bottom_thickness_vs_si_width_type '{' float_pair_list '}'  */
#line 558 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_bottom_thickness_vs_si_width().set_sr_list(v_float_pair_list);
    v_float_pair_list.clear();
  }
#line 2842 "generated/itf_parser.cpp"
    break;

  case 120: /* bottom_thickness_vs_si_width_type: K_RESISTIVE_ONLY  */
#line 566 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_bottom_thickness_vs_si_width().set_type("RESISTIVE_ONLY");
  }
#line 2850 "generated/itf_parser.cpp"
    break;

  case 121: /* bottom_thickness_vs_si_width_type: K_CAPACITIVE_ONLY  */
#line 570 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_bottom_thickness_vs_si_width().set_type("CAPACITIVE_ONLY");
  }
#line 2858 "generated/itf_parser.cpp"
    break;

  case 122: /* float_pair_list: float_pair_list '(' NUMBER ',' NUMBER ')'  */
#line 577 "core/parser/itf/itf_parser.yy"
  { v_float_pair_list.push_back({(yyvsp[-3].dval), (yyvsp[-1].dval)}); }
#line 2864 "generated/itf_parser.cpp"
    break;

  case 123: /* float_pair_list: float_pair_list '(' NUMBER NUMBER ')'  */
#line 579 "core/parser/itf/itf_parser.yy"
  { v_float_pair_list.push_back({(yyvsp[-2].dval), (yyvsp[-1].dval)}); }
#line 2870 "generated/itf_parser.cpp"
    break;

  case 125: /* t0: K_T0 '=' NUMBER  */
#line 585 "core/parser/itf/itf_parser.yy"
  {
    v_t0 = (yyvsp[0].dval);
  }
#line 2878 "generated/itf_parser.cpp"
    break;

  case 126: /* crt_stmt: crt1  */
#line 591 "core/parser/itf/itf_parser.yy"
        { itfData->conductor.set_crt1(v_crt1); }
#line 2884 "generated/itf_parser.cpp"
    break;

  case 127: /* crt_stmt: crt2  */
#line 592 "core/parser/itf/itf_parser.yy"
        { itfData->conductor.set_crt2(v_crt2); }
#line 2890 "generated/itf_parser.cpp"
    break;

  case 129: /* crt1: K_CRT1 '=' NUMBER  */
#line 598 "core/parser/itf/itf_parser.yy"
  {
    v_crt1 = (yyvsp[0].dval);
  }
#line 2898 "generated/itf_parser.cpp"
    break;

  case 130: /* crt2: K_CRT2 '=' NUMBER  */
#line 605 "core/parser/itf/itf_parser.yy"
  {
    v_crt2 = (yyvsp[0].dval);
  }
#line 2906 "generated/itf_parser.cpp"
    break;

  case 132: /* siw_crt1_crt2_list: siw_crt1_crt2_list '(' NUMBER ',' NUMBER ',' NUMBER ')'  */
#line 619 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.add_si_width_crt((yyvsp[-5].dval), (yyvsp[-3].dval), (yyvsp[-1].dval));
  }
#line 2914 "generated/itf_parser.cpp"
    break;

  case 133: /* siw_crt1_crt2_list: siw_crt1_crt2_list '(' NUMBER NUMBER NUMBER ')'  */
#line 623 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.add_si_width_crt((yyvsp[-3].dval), (yyvsp[-2].dval), (yyvsp[-1].dval));
  }
#line 2922 "generated/itf_parser.cpp"
    break;

  case 136: /* s_w_list: s_w_list '(' NUMBER ',' NUMBER ')'  */
#line 637 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.add_density_box_weight(int((yyvsp[-3].dval)), (yyvsp[-1].dval));
  }
#line 2930 "generated/itf_parser.cpp"
    break;

  case 137: /* s_w_list: s_w_list '(' NUMBER NUMBER ')'  */
#line 641 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.add_density_box_weight(int((yyvsp[-2].dval)), (yyvsp[-1].dval));
  }
#line 2938 "generated/itf_parser.cpp"
    break;

  case 139: /* drop_factor: K_DROP_FACTOR '=' NUMBER  */
#line 649 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_drop_factor((yyvsp[0].dval));
  }
#line 2946 "generated/itf_parser.cpp"
    break;

  case 140: /* etch_stmt: K_ETCH '=' NUMBER  */
#line 656 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_etch((yyvsp[0].dval)); }
#line 2952 "generated/itf_parser.cpp"
    break;

  case 141: /* etch_stmt: K_CAPACITIVE_ONLY_ETCH '=' NUMBER  */
#line 658 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_capacitive_only_etch((yyvsp[0].dval)); }
#line 2958 "generated/itf_parser.cpp"
    break;

  case 142: /* etch_stmt: K_RESISTIVE_ONLY_ETCH '=' NUMBER  */
#line 660 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_resistive_only_etch((yyvsp[0].dval)); }
#line 2964 "generated/itf_parser.cpp"
    break;

  case 143: /* $@4: %empty  */
#line 665 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 2973 "generated/itf_parser.cpp"
    break;

  case 145: /* etch_effect_type: K_RESISTIVE_ONLY  */
#line 679 "core/parser/itf/itf_parser.yy"
                    { v_etch_effect_type = "RESISTIVE_ONLY"; }
#line 2979 "generated/itf_parser.cpp"
    break;

  case 146: /* etch_effect_type: K_CAPACITIVE_ONLY  */
#line 680 "core/parser/itf/itf_parser.yy"
                    { v_etch_effect_type = "CAPACITIVE_ONLY"; }
#line 2985 "generated/itf_parser.cpp"
    break;

  case 147: /* etch_effect_type: K_ETCH_FROM_TOP  */
#line 681 "core/parser/itf/itf_parser.yy"
                    { v_etch_effect_type = "ETCH_FROM_TOP"; }
#line 2991 "generated/itf_parser.cpp"
    break;

  case 153: /* widths: K_WIDTHS '{' float_list '}'  */
#line 694 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("WIDTHS", v_float_list);
    v_float_list.clear();
  }
#line 3000 "generated/itf_parser.cpp"
    break;

  case 154: /* values: K_VALUES '{' float_list '}'  */
#line 702 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("VALUES", v_float_list);
    v_float_list.clear();
  }
#line 3009 "generated/itf_parser.cpp"
    break;

  case 155: /* fill_stmt: K_FILL_RATIO '=' NUMBER  */
#line 710 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_fill_ratio((yyvsp[0].dval)); }
#line 3015 "generated/itf_parser.cpp"
    break;

  case 156: /* fill_stmt: K_FILL_SPACING '=' NUMBER  */
#line 712 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_fill_spacing((yyvsp[0].dval)); }
#line 3021 "generated/itf_parser.cpp"
    break;

  case 157: /* fill_stmt: K_FILL_WIDTH '=' NUMBER  */
#line 714 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_fill_width((yyvsp[0].dval)); }
#line 3027 "generated/itf_parser.cpp"
    break;

  case 159: /* fill_type: K_GROUNDED  */
#line 720 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_fill_type("GROUNDED"); }
#line 3033 "generated/itf_parser.cpp"
    break;

  case 160: /* fill_type: K_FLOATING  */
#line 722 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_fill_type("FLOATING"); }
#line 3039 "generated/itf_parser.cpp"
    break;

  case 161: /* gate_to_contact_smin: K_GATE_TO_CONTACT_SMIN '=' NUMBER  */
#line 727 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_gate_to_contact_smin((yyvsp[0].dval));
  }
#line 3047 "generated/itf_parser.cpp"
    break;

  case 162: /* gate_to_diffusion_cap: K_GATE_TO_DIFFUSION_CAP '{' number_of_tables model_list '}'  */
#line 737 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_gate_to_diffusion_cap().set_table_count(v_number_of_tables);
  }
#line 3055 "generated/itf_parser.cpp"
    break;

  case 163: /* number_of_tables: K_NUMBER_OF_TABLES '=' NUMBER  */
#line 744 "core/parser/itf/itf_parser.yy"
  {
    v_number_of_tables = int((yyvsp[0].dval));
  }
#line 3063 "generated/itf_parser.cpp"
    break;

  case 166: /* $@5: %empty  */
#line 756 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("GATE_TO_CONTACT_SPACINGS", "CONTACT_TO_CONTACT_SPACINGS", "CAPS_PER_MICRON");
    v_is_lut_working = 1;
  }
#line 3072 "generated/itf_parser.cpp"
    break;

  case 167: /* model: model_name $@5 '{' contact_to_contact_spacings gate_to_contact_spacings caps_per_micron '}'  */
#line 765 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_gate_to_diffusion_cap().add_model(v_model_name.c_str(), v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3082 "generated/itf_parser.cpp"
    break;

  case 168: /* model_name: KEYWORD  */
#line 773 "core/parser/itf/itf_parser.yy"
            { v_model_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 3088 "generated/itf_parser.cpp"
    break;

  case 169: /* model_name: PROCESS_NAME  */
#line 774 "core/parser/itf/itf_parser.yy"
               { v_model_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 3094 "generated/itf_parser.cpp"
    break;

  case 170: /* contact_to_contact_spacings: K_CONTACT_TO_CONTACT_SPACINGS '{' float_list '}'  */
#line 779 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("CONTACT_TO_CONTACT_SPACINGS", v_float_list);
    v_float_list.clear();
  }
#line 3103 "generated/itf_parser.cpp"
    break;

  case 171: /* gate_to_contact_spacings: K_GATE_TO_CONTACT_SPACINGS '{' float_list '}'  */
#line 787 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("GATE_TO_CONTACT_SPACINGS", v_float_list);
    v_float_list.clear();
  }
#line 3112 "generated/itf_parser.cpp"
    break;

  case 172: /* caps_per_micron: K_CAPS_PER_MICRON '{' float_list '}'  */
#line 795 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("CAPS_PER_MICRON", v_float_list);
    v_float_list.clear();
  }
#line 3121 "generated/itf_parser.cpp"
    break;

  case 173: /* $@6: %empty  */
#line 803 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "THICKNESS_CHANGES");
    v_is_lut_working = 1;
  }
#line 3130 "generated/itf_parser.cpp"
    break;

  case 174: /* ild_vs_width_and_spacing: K_ILD_VS_WIDTH_AND_SPACING $@6 '{' ild_diel_layer_token '=' layer_name widths spacings thickness_changes '}'  */
#line 813 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_ild_vws_title(v_layer_name.c_str());
    itfData->conductor.set_ild_vws_lut(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3141 "generated/itf_parser.cpp"
    break;

  case 177: /* thickness_changes: K_THICKNESS_CHANGES '{' float_list '}'  */
#line 828 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("THICKNESS_CHANGES", v_float_list);
    v_float_list.clear();
  }
#line 3150 "generated/itf_parser.cpp"
    break;

  case 179: /* layer_type_value: KEYWORD  */
#line 839 "core/parser/itf/itf_parser.yy"
          { itfData->conductor.set_layer_type((yyvsp[0].string)); }
#line 3156 "generated/itf_parser.cpp"
    break;

  case 185: /* density_polynomial_orders: K_DENSITY_POLYNOMIAL_ORDERS equal_op '{' int_comma_list '}'  */
#line 865 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_pbtv().set_density_polynomial_orders(v_int_list);
    v_int_list.clear();
  }
#line 3165 "generated/itf_parser.cpp"
    break;

  case 188: /* width_polynomial_orders: K_WIDTH_POLYNOMIAL_ORDERS equal_op '{' int_comma_list '}'  */
#line 878 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_pbtv().set_width_polynomial_orders(v_int_list);
    v_int_list.clear();
  }
#line 3174 "generated/itf_parser.cpp"
    break;

  case 189: /* width_ranges: K_WIDTH_RANGES equal_op '{' float_comma_list '}'  */
#line 886 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_pbtv().set_width_ranges(v_float_list);
    v_float_list.clear();
  }
#line 3183 "generated/itf_parser.cpp"
    break;

  case 190: /* int_comma_list: int_comma_list NUMBER ','  */
#line 893 "core/parser/itf/itf_parser.yy"
                             { v_int_list.push_back(int((yyvsp[-1].dval))); }
#line 3189 "generated/itf_parser.cpp"
    break;

  case 191: /* int_comma_list: int_comma_list NUMBER  */
#line 894 "core/parser/itf/itf_parser.yy"
                             { v_int_list.push_back(int((yyvsp[0].dval))); }
#line 3195 "generated/itf_parser.cpp"
    break;

  case 193: /* float_comma_list: float_comma_list NUMBER ','  */
#line 899 "core/parser/itf/itf_parser.yy"
                              { v_float_list.push_back((yyvsp[-1].dval)); }
#line 3201 "generated/itf_parser.cpp"
    break;

  case 194: /* float_comma_list: float_comma_list NUMBER  */
#line 900 "core/parser/itf/itf_parser.yy"
                              { v_float_list.push_back((yyvsp[0].dval)); }
#line 3207 "generated/itf_parser.cpp"
    break;

  case 196: /* polynomial_valueicients_lists: polynomial_valueicients_lists K_POLYNOMIAL_COEFFICIENTS equal_op '{' float_comma_list '}'  */
#line 909 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_pbtv().add_polynomial_coefficients(v_float_list);
    v_float_list.clear();
  }
#line 3216 "generated/itf_parser.cpp"
    break;

  case 199: /* tuple_3_list: tuple_3_list '(' NUMBER NUMBER NUMBER ')'  */
#line 925 "core/parser/itf/itf_parser.yy"
  {

  }
#line 3224 "generated/itf_parser.cpp"
    break;

  case 201: /* thickness_bounds: K_THICKNESS_BOUNDS '{' NUMBER NUMBER '}'  */
#line 933 "core/parser/itf/itf_parser.yy"
  {

  }
#line 3232 "generated/itf_parser.cpp"
    break;

  case 202: /* rpsq_stmt: K_RPSQ '=' NUMBER  */
#line 939 "core/parser/itf/itf_parser.yy"
                    { itfData->conductor.set_rpsq((yyvsp[0].dval)); }
#line 3238 "generated/itf_parser.cpp"
    break;

  case 203: /* rpsq_stmt: rho  */
#line 940 "core/parser/itf/itf_parser.yy"
                    { itfData->conductor.set_rho(v_rho); }
#line 3244 "generated/itf_parser.cpp"
    break;

  case 208: /* rho: K_RHO '=' NUMBER  */
#line 948 "core/parser/itf/itf_parser.yy"
                   { v_rho = (yyvsp[0].dval); }
#line 3250 "generated/itf_parser.cpp"
    break;

  case 209: /* rpsq_vs_si_width: K_RPSQ_VS_SI_WIDTH '{' float_pair_list '}'  */
#line 955 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_rpsq_vs_si_width(v_float_pair_list);
    v_float_pair_list.clear();
  }
#line 3259 "generated/itf_parser.cpp"
    break;

  case 210: /* $@7: %empty  */
#line 963 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 3268 "generated/itf_parser.cpp"
    break;

  case 211: /* rpsq_vs_width_and_spacing: K_RPSQ_VS_WIDTH_AND_SPACING $@7 '{' spacings widths values '}'  */
#line 972 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_rpsq_vws(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3278 "generated/itf_parser.cpp"
    break;

  case 212: /* $@8: %empty  */
#line 981 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("THICKNESS", "WIDTH", "VALUES");
    v_is_lut_working = 1;
  }
#line 3287 "generated/itf_parser.cpp"
    break;

  case 213: /* rho_vs_si_width_and_thickness: K_RHO_VS_SI_WIDTH_AND_THICKNESS $@8 '{' width_list thickness_list values '}'  */
#line 990 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_rho_vs_si_width_and_thickness(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3297 "generated/itf_parser.cpp"
    break;

  case 214: /* width_list: K_WIDTH '{' float_list '}'  */
#line 999 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("WIDTH", v_float_list);
    v_float_list.clear();
  }
#line 3306 "generated/itf_parser.cpp"
    break;

  case 215: /* thickness_list: K_THICKNESS '{' float_list '}'  */
#line 1007 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("THICKNESS", v_float_list);
    v_float_list.clear();
  }
#line 3315 "generated/itf_parser.cpp"
    break;

  case 216: /* $@9: %empty  */
#line 1015 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 3324 "generated/itf_parser.cpp"
    break;

  case 217: /* rho_vs_width_and_spacing: K_RHO_VS_WIDTH_AND_SPACING $@9 '{' spacings widths values '}'  */
#line 1024 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_rho_vws(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3334 "generated/itf_parser.cpp"
    break;

  case 218: /* side_tangent: K_SIDE_TANGENT '=' NUMBER  */
#line 1033 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_side_tangent((yyvsp[0].dval)); }
#line 3340 "generated/itf_parser.cpp"
    break;

  case 220: /* thickness_vs_density: K_THICKNESS_VS_DENSITY thickness_vs_density_type '{' float_pair_list '}'  */
#line 1040 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.get_thickness_vs_density().set_dr_list(v_float_pair_list);
    v_float_pair_list.clear();
  }
#line 3349 "generated/itf_parser.cpp"
    break;

  case 221: /* thickness_vs_density_type: K_RESISTIVE_ONLY  */
#line 1048 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.get_thickness_vs_density().set_type("RESISTIVE_ONLY"); }
#line 3355 "generated/itf_parser.cpp"
    break;

  case 222: /* thickness_vs_density_type: K_CAPACITIVE_ONLY  */
#line 1050 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.get_thickness_vs_density().set_type("CAPACITIVE_ONLY"); }
#line 3361 "generated/itf_parser.cpp"
    break;

  case 224: /* $@10: %empty  */
#line 1056 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 3370 "generated/itf_parser.cpp"
    break;

  case 225: /* thickness_vs_width_and_spacing: K_THICKNESS_VS_WIDTH_AND_SPACING $@10 thickness_vs_width_and_spacing_type '{' spacings widths values '}'  */
#line 1066 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_thickness_vws_lut(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3380 "generated/itf_parser.cpp"
    break;

  case 226: /* thickness_vs_width_and_spacing_type: K_RESISTIVE_ONLY  */
#line 1075 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_thickness_vws_title("RESISTIVE_ONLY"); }
#line 3386 "generated/itf_parser.cpp"
    break;

  case 227: /* thickness_vs_width_and_spacing_type: K_CAPACITIVE_ONLY  */
#line 1077 "core/parser/itf/itf_parser.yy"
  { itfData->conductor.set_thickness_vws_title("CAPACITIVE_ONLY"); }
#line 3392 "generated/itf_parser.cpp"
    break;

  case 234: /* $@11: %empty  */
#line 1099 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 3401 "generated/itf_parser.cpp"
    break;

  case 235: /* bottom_thickness_vs_width_and_spacing: K_BOTTOM_THICKNESS_VS_WIDTH_AND_SPACING $@11 '{' spacings widths values '}'  */
#line 1108 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_tvf_bt_vws(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3411 "generated/itf_parser.cpp"
    break;

  case 236: /* $@12: %empty  */
#line 1117 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("WIDTHS", "DELTAPD", "VALUES");
    v_is_lut_working = 1;
  }
#line 3420 "generated/itf_parser.cpp"
    break;

  case 237: /* bottom_thickness_vs_width_and_deltapd: K_BOTTOM_THICKNESS_VS_WIDTH_AND_DELTAPD $@12 '{' deltapd widths values '}'  */
#line 1126 "core/parser/itf/itf_parser.yy"
  {
    itfData->conductor.set_tvf_bt_vwd(v_lut);
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3430 "generated/itf_parser.cpp"
    break;

  case 238: /* deltapd: K_DELTAPD '{' float_list '}'  */
#line 1135 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_data_list<float>("DELTAPD", v_float_list);
    v_float_list.clear();
  }
#line 3439 "generated/itf_parser.cpp"
    break;

  case 244: /* linked_to: K_LINKED_TO '=' layer_name  */
#line 1160 "core/parser/itf/itf_parser.yy"
  {

  }
#line 3447 "generated/itf_parser.cpp"
    break;

  case 246: /* raised_diffusion_thickness: K_RAISED_DIFFUSION_THICKNESS '=' NUMBER  */
#line 1171 "core/parser/itf/itf_parser.yy"
  {

  }
#line 3455 "generated/itf_parser.cpp"
    break;

  case 247: /* raised_diffusion_to_gate_smin: K_RAISED_DIFFUSION_TO_GATE_SMIN '=' NUMBER  */
#line 1178 "core/parser/itf/itf_parser.yy"
  {

  }
#line 3463 "generated/itf_parser.cpp"
    break;

  case 423: /* $@13: %empty  */
#line 1445 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_via_name(v_layer_name.c_str());
  }
#line 3471 "generated/itf_parser.cpp"
    break;

  case 439: /* from: K_FROM '=' layer_name  */
#line 1475 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_from(v_layer_name.c_str());
  }
#line 3479 "generated/itf_parser.cpp"
    break;

  case 440: /* to: K_TO '=' layer_name  */
#line 1482 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_to(v_layer_name.c_str());
  }
#line 3487 "generated/itf_parser.cpp"
    break;

  case 441: /* via_wmin: K_WMIN '=' NUMBER  */
#line 1489 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_wmin((yyvsp[0].dval));
  }
#line 3495 "generated/itf_parser.cpp"
    break;

  case 442: /* via_smin: K_SMIN '=' NUMBER  */
#line 1496 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_smin((yyvsp[0].dval));
  }
#line 3503 "generated/itf_parser.cpp"
    break;

  case 443: /* via_layer_type: K_LAYER_TYPE '=' layer_name  */
#line 1503 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_layer_type(v_layer_name.c_str());
  }
#line 3511 "generated/itf_parser.cpp"
    break;

  case 444: /* via_side_tangent: K_SIDE_TANGENT '=' NUMBER  */
#line 1510 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_side_tangent((yyvsp[0].dval));
  }
#line 3519 "generated/itf_parser.cpp"
    break;

  case 445: /* via_side_tangent: K_SIDE_TANGENT '=' '(' NUMBER ',' NUMBER ')'  */
#line 1514 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_side_tangent((yyvsp[-3].dval), (yyvsp[-1].dval));
  }
#line 3527 "generated/itf_parser.cpp"
    break;

  case 446: /* crt_property: crt1  */
#line 1521 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_crt1(v_crt1);
  }
#line 3535 "generated/itf_parser.cpp"
    break;

  case 447: /* crt_property: crt2  */
#line 1524 "core/parser/itf/itf_parser.yy"
              { itfData->via.set_crt2(v_crt2); }
#line 3541 "generated/itf_parser.cpp"
    break;

  case 449: /* crt_property: t0  */
#line 1526 "core/parser/itf/itf_parser.yy"
              { itfData->via.set_t0(v_t0); }
#line 3547 "generated/itf_parser.cpp"
    break;

  case 451: /* area_crt1_crt2_list: area_crt1_crt2_list '(' NUMBER ',' NUMBER ',' NUMBER ')'  */
#line 1537 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.add_area_crt1_crt2((yyvsp[-5].dval), (yyvsp[-3].dval), (yyvsp[-1].dval));
  }
#line 3555 "generated/itf_parser.cpp"
    break;

  case 453: /* rho_property: rho  */
#line 1544 "core/parser/itf/itf_parser.yy"
              { itfData->via.set_rho(v_rho); }
#line 3561 "generated/itf_parser.cpp"
    break;

  case 457: /* rpv: K_RPV '=' NUMBER  */
#line 1552 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_rpv((yyvsp[0].dval));
  }
#line 3569 "generated/itf_parser.cpp"
    break;

  case 458: /* area: K_AREA '=' NUMBER  */
#line 1559 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_area((yyvsp[0].dval));
  }
#line 3577 "generated/itf_parser.cpp"
    break;

  case 460: /* area_rpv_list: area_rpv_list '(' NUMBER ',' NUMBER ')'  */
#line 1572 "core/parser/itf/itf_parser.yy"
  { itfData->via.add_area_rpv((yyvsp[-3].dval), (yyvsp[-1].dval)); }
#line 3583 "generated/itf_parser.cpp"
    break;

  case 463: /* etch_property: etch_vs_width_and_spacing  */
#line 1579 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_etch_width_spacing(v_etch_effect_type.c_str(), v_lut);
    v_etch_effect_type.clear();
    v_lut.clear();
    v_is_lut_working = 0;
  }
#line 3594 "generated/itf_parser.cpp"
    break;

  case 465: /* etch_property: K_CAPACITIVE_ONLY_ETCH '=' NUMBER  */
#line 1587 "core/parser/itf/itf_parser.yy"
  { itfData->via.set_capacitive_only_etch((yyvsp[0].dval)); }
#line 3600 "generated/itf_parser.cpp"
    break;

  case 466: /* $@14: %empty  */
#line 1592 "core/parser/itf/itf_parser.yy"
  {
    v_lut.set_names("GATE_TO_CONTACT_SPACINGS", "CONTACT_TO_CONTACT_SPACINGS", "VALUES");
    v_is_lut_working = 1;
  }
#line 3609 "generated/itf_parser.cpp"
    break;

  case 467: /* etch_vs_contact_and_gate_spacings: K_ETCH_VS_CONTACT_AND_GATE_SPACINGS $@14 K_CAPACITIVE_ONLY '{' etch_vs_contact_and_gate_spacings_property '}'  */
#line 1599 "core/parser/itf/itf_parser.yy"
  {
    v_is_lut_working = 0;
  }
#line 3617 "generated/itf_parser.cpp"
    break;

  case 468: /* etch_vs_contact_and_gate_spacings_property: table  */
#line 1606 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.get_etch_contact_gate().add_table("", v_lut);
    v_lut.clear();
  }
#line 3626 "generated/itf_parser.cpp"
    break;

  case 469: /* etch_vs_contact_and_gate_spacings_property: number_of_tables name_tables  */
#line 1611 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.get_etch_contact_gate().set_table_count(v_number_of_tables);
    v_lut.clear();
  }
#line 3635 "generated/itf_parser.cpp"
    break;

  case 471: /* name_tables: name_tables table_name '{' table '}'  */
#line 1628 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.get_etch_contact_gate().add_table(v_table_name.c_str(), v_lut);
    v_lut.clear();

    v_lut.set_names("GATE_TO_CONTACT_SPACINGS", "CONTACT_TO_CONTACT_SPACINGS", "VALUES");
  }
#line 3646 "generated/itf_parser.cpp"
    break;

  case 473: /* table_name: KEYWORD  */
#line 1638 "core/parser/itf/itf_parser.yy"
          { v_table_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 3652 "generated/itf_parser.cpp"
    break;

  case 474: /* table_name: PROCESS_NAME  */
#line 1639 "core/parser/itf/itf_parser.yy"
               { v_table_name = (yyvsp[0].string) ? (yyvsp[0].string) : ""; }
#line 3658 "generated/itf_parser.cpp"
    break;

  case 475: /* $@15: %empty  */
#line 1644 "core/parser/itf/itf_parser.yy"
  {
    v_etch_wlv_lut.set_names("WIDTHS", "LENGTHS", "VALUES");
  }
#line 3666 "generated/itf_parser.cpp"
    break;

  case 476: /* $@16: %empty  */
#line 1649 "core/parser/itf/itf_parser.yy"
    {
      v_etch_wlv_lut.set_data_list<float>("LENGTHS", v_float_list);
      v_float_list.clear();
    }
#line 3675 "generated/itf_parser.cpp"
    break;

  case 477: /* $@17: %empty  */
#line 1654 "core/parser/itf/itf_parser.yy"
    {
      v_etch_wlv_lut.set_data_list<float>("WIDTHS", v_float_list);
      v_float_list.clear();
    }
#line 3684 "generated/itf_parser.cpp"
    break;

  case 478: /* $@18: %empty  */
#line 1659 "core/parser/itf/itf_parser.yy"
    {
      v_etch_wlv_lut.set_data_list<std::pair<float, float>>("VALUES", v_float_pair_list);
      v_float_pair_list.clear();
    }
#line 3693 "generated/itf_parser.cpp"
    break;

  case 479: /* etch_vs_width_and_length: K_ETCH_VS_WIDTH_AND_LENGTH $@15 etch_width_length_effect_type '{' K_LENGTHS '{' float_list '}' $@16 K_WIDTHS '{' float_list '}' $@17 K_VALUES '{' float_pair_list '}' $@18 '}'  */
#line 1664 "core/parser/itf/itf_parser.yy"
  {
    itfData->via.set_etch_width_length(v_etch_effect_type.c_str(), v_etch_wlv_lut);
    v_etch_effect_type.clear();
    v_etch_wlv_lut.clear();
  }
#line 3703 "generated/itf_parser.cpp"
    break;

  case 480: /* etch_width_length_effect_type: K_RESISTIVE_ONLY  */
#line 1672 "core/parser/itf/itf_parser.yy"
                    { v_etch_effect_type = "RESISTIVE_ONLY"; }
#line 3709 "generated/itf_parser.cpp"
    break;

  case 481: /* etch_width_length_effect_type: K_CAPACITIVE_ONLY  */
#line 1673 "core/parser/itf/itf_parser.yy"
                    { v_etch_effect_type = "CAPACITIVE_ONLY"; }
#line 3715 "generated/itf_parser.cpp"
    break;

  case 482: /* etch_width_length_effect_type: %empty  */
#line 1675 "core/parser/itf/itf_parser.yy"
  { v_etch_effect_type.clear(); }
#line 3721 "generated/itf_parser.cpp"
    break;


#line 3725 "generated/itf_parser.cpp"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;
  *++yylsp = yyloc;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == ITF_EMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (&yylloc, YY_("syntax error"));
    }

  yyerror_range[1] = yylloc;
  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= ITF_EOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == ITF_EOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval, &yylloc);
          yychar = ITF_EMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;

      yyerror_range[1] = *yylsp;
      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp, yylsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  yyerror_range[2] = yylloc;
  ++yylsp;
  YYLLOC_DEFAULT (*yylsp, yyerror_range, 2);

  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (&yylloc, YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != ITF_EMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval, &yylloc);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp, yylsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 1686 "core/parser/itf/itf_parser.yy"


} // namespace itf

void itf_error(ITF_LTYPE* yylloc_param,
               const char* s) {
  std::cerr << itf::itfrFname() << ":"
            << yylloc_param->last_line << ":"
            << yylloc_param->last_column << ": error: "
            << s << std::endl;
}
