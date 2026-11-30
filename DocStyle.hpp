/**
 *  @brief Superclass for implementing DSP filters.
 *
 *  The GrFilter class serves as a base class for implementing digital signal processing (DSP) filters.It encapsulates common functionality related to filter management, customization, and parameter changes.
 *
 *  A digital filter is a mathematical algorithm or software component used to modify or manipulate digital signals. It operates on discrete-time signals, represented as a sequence of discrete samples or values.
 *  This is an example of using a variable named `outString` in the description.
 *
 *  The primary purpose of a digital filter is to modify the characteristics of a signal by selectively attenuating or amplifying specific frequencies or frequency ranges.
 *
 *  Example Usage:
 *  @code
 *  GrFile file("data.bin", GrFile::Mode::ReadWrite);
 *  u32_t value;
 *  file.readInt32(value); // Reads an integer from the file.
 *  file.seek(0, GrFile::SeekOrigin::End); // Moves the file pointer to the end of the file.
 *  file.write(3.14f); // Writes a floating-point number to the file.
 *  file.close(); // Closes the file when done.
 *  @endcode
 */



/**
 *  @brief Title.
 *
 *  Description.
 *
 *  @param [in,out] name Description.
 *
 *  @return Description.
 *  @return Gr::SUCCESS if successful, or an error code otherwise.
 *
 *  @throws A `gr_err_t` value if the end of the file (EOF) or an error is encountered.
 *
 *  @see OtherFunction()
 */



/*
 *  Title
 *
 ********************************************************************************/



Class Variable Names

gName        // global variable (g), static variables in C++ classes
mName        // member variable (m)
_mName       // protected or private member variable (m) used only by the system


i32_t mSampleRate;  //!< Samples per sesond, importent for many filter functions.


// [0 - 180]    Describes range, in this example from 0 to 180.
// [>0 - <1]    Describes range, greater than 0 and less than 1.



// Code Style


i32_t *ptrA, *ptrB;     // C code style


Code Style Example
    https://www.scintilla.org/SciCoding.html

Indentation: 4 spaces.
Classes & structs naming: CamelCaseNaming.
Files naming: GrName.hpp, GrName.cpp.
Public member naming: mName.
Private member naming: _mName.


Names

TTF_MAX                 // Constant.
GrMyClass::TESTMODE     // Constant, defines in Class.

GrMyClass               // Class and structure names.

gVariableName           // Global variable.
mVariableName           // Member variable, member of class or struct.
_mVariableName          // Variable used for class-internal purpose.

methodName()            //
_methodName()           // Method used for class-internal purpose.


p0, p1, p2              // Variables for many elements.

minX, maxX              // instead of xMax, xMin.

GrString texts;         // Use plural form for the name of an array.
