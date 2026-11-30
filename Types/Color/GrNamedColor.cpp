//
//  GrNamedColor.cpp
//  GrLib
//
//  Created by Roald Christesen on 18.04.16.
//

#include "GrNamedColor.h"
#include "Gr.h"



const GrNamedColor GrNamedColor::gGretagMacbethColors[GrNamedColor::GretagMacbethColorCount] = {
	GrNamedColor("Dark Skin", 0.3703669795f, 0.2464789807f, 0.2012359808f),
	GrNamedColor("Light Skin", 0.7181048295f, 0.5002517739f, 0.4264286259f),
	GrNamedColor("Blue Sky", 0.2908522164f, 0.4041199359f, 0.5455558099f),
	GrNamedColor("Foliage", 0.287083238f, 0.3506675822f, 0.1866178378f),
	GrNamedColor("Blue Flower", 0.429983978f, 0.4224307622f, 0.6352178225f),
	GrNamedColor("Bluish Green", 0.3301289387f, 0.6994888228f, 0.6090943771f),
	GrNamedColor("Orange", 0.8287937743f, 0.3982452125f, 0.1195696956f),
	GrNamedColor("Purpish Blue", 0.2046540017f, 0.2802319371f, 0.6117189288f),
	GrNamedColor("Moderate Red", 0.7061417563f, 0.2324101625f, 0.3085069047f),
	GrNamedColor("Purple", 0.2864881361f, 0.1649195087f, 0.3436026551f),
	GrNamedColor("Yellow Green", 0.5679865721f, 0.6955214771f, 0.1538872358),
	GrNamedColor("Orange Yellow", 0.8646066987f, 0.562371252f, 0.0726482033),
	GrNamedColor("Blue", 0.1029068437f, 0.1827878233f, 0.5125047684),
	GrNamedColor("Green", 0.2364995804f, 0.5215075914f, 0.2120088502),
	GrNamedColor("Red", 0.6238193332f, 0.1143205921f, 0.1691004807),
	GrNamedColor("Yellow", 0.9103074693f, 0.7318379492f, 0),
	GrNamedColor("Magenta", 0.6817425803f, 0.236255436f, 0.5257190814f),
	GrNamedColor("Cyan", 0, 0.4640421149f, 0.6058594644f),
	GrNamedColor("White 95", 0.9507591363f, 0.9519798581f, 0.9390554665f),
	GrNamedColor("Neutral 80", 0.739360647f, 0.7474631876f, 0.7482719158f),
	GrNamedColor("Neutral 65", 0.563057908f, 0.5717860685f, 0.573540856f),
	GrNamedColor("Neutral 50", 0.3977111467f, 0.3996337835f, 0.4010986496f),
	GrNamedColor("Neutral 35", 0.25506981f, 0.260639353f, 0.2667887388f),
	GrNamedColor("Black 20", 0.1434958419f, 0.1454947738f, 0.149797818f)
};

const GrNamedColor GrNamedColor::gCrayolaColors[GrNamedColor::CrayolaColorCount] = {
	GrNamedColor("Red", 0xC91111),
	GrNamedColor("Red Orange", 0xD84E09),
	GrNamedColor("Orange", 0xFF8000),
	GrNamedColor("Yellow", 0xF6EB20),
	GrNamedColor("Yellow Green", 0x51C201),
	GrNamedColor("Green", 0x1C8E0D),
	GrNamedColor("Sky Blue", 0x09C5F4),
	GrNamedColor("Blue", 0x2862B9),
	GrNamedColor("Violet (Purple)", 0x7E44BC),
	GrNamedColor("White", 0xFFFFFF),
	GrNamedColor("Brown", 0x943F07),
	GrNamedColor("Black", 0x000000),
	
	GrNamedColor("Aqua Green", 0x5BD2C0),
	GrNamedColor("Golden Yellow", 0xF6E120),
	GrNamedColor("Gray", 0x808080),
	GrNamedColor("Jade Green", 0x7E9156),
	GrNamedColor("Light Blue", 0x83AFDB),
	GrNamedColor("Magenta", 0xF863CB),
	GrNamedColor("Mahogany", 0xB44848),
	GrNamedColor("Peach", 0xF5D4B4),
	GrNamedColor("Pink", 0xFCA8CC),
	GrNamedColor("Tan", 0xCC8454),
	GrNamedColor("Light Brown", 0xBF6A1F),
	GrNamedColor("Yellow Orange", 0xFD9800),
	
	GrNamedColor("Bronze Yellow", 0xA78B00),
	GrNamedColor("Cool Gray", 0x788193),
	GrNamedColor("Dark Brown", 0x514E49),
	GrNamedColor("Green Blue", 0x098FAB),
	GrNamedColor("Lemon Yellow", 0xF4FA9F),
	GrNamedColor("Light Orange", 0xFED8B1),
	GrNamedColor("Maroon", 0xA32E12),
	GrNamedColor("Pine Green", 0x007872),
	GrNamedColor("Raspberry", 0xAA0570),
	GrNamedColor("Salmon", 0xFFD3CB),
	GrNamedColor("Slate", 0x7C7C99),
	GrNamedColor("Turquoise", 0x17BFDD),
	
	GrNamedColor("Bubble Gum", 0xFFC1CC),
	GrNamedColor("Cerulean", 0x006A93),
	GrNamedColor("Gold", 0x867200),
	GrNamedColor("Harvest Gold", 0xE2B631),
	GrNamedColor("Lime Green", 0x6EEB6E),
	GrNamedColor("Mango", 0xFFC800),
	GrNamedColor("Mauve", 0xCC99BA),
	GrNamedColor("Navy Blue", 0x00003B),
	GrNamedColor("Orchid", 0xBC6CAC),
	GrNamedColor("Pale Rose", 0xDCCCD7),
	GrNamedColor("Sand", 0xEBE1C2),
	GrNamedColor("Silver", 0xA6AAAE),
	GrNamedColor("Taupe", 0xB99685),
	GrNamedColor("Teal", 0x0086A7),
	
	GrNamedColor("Amethyst", 0x9966CC),
	GrNamedColor("Auro Metal Saurus", 0x6E7F80),
	GrNamedColor("Baby Blue", 0x0070FF),
	GrNamedColor("Ball Blue", 0x21ABCD),
	GrNamedColor("Dollar Bill", 0x85BB65),
	GrNamedColor("Electric Green", 0x32CD32),
	GrNamedColor("Guppie Green", 0x00FF7F),
	GrNamedColor("Meat Brown", 0xE5B73B),
	GrNamedColor("Platinum", 0xE2E3E4),
	GrNamedColor("Rose Red", 0xFF007F),
	GrNamedColor("Sandstorm", 0xECD540),
	GrNamedColor("Spiro Disco Ball", 0x0FC0FC),
	GrNamedColor("Toolbox", 0x746CC0),
	GrNamedColor("UFO Green", 0x3CD070)
};
