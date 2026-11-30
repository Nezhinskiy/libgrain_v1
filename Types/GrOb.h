//
//  GrOb.h
//  GrLib
//
//  Created by Roald Christesen on 17.11.15.
//

/**
 *  @brief Base Object Class.
 *
 *  GrOb serves as a foundational class designed for inheritance by other classes.
 *  It provides essential features such as class naming and the ability to send text messages to objects.
 *  By inheriting from this class, other classes can build upon these functionalities and create more specialized objects.
 */

#ifndef __GrOb_h__
#define __GrOb_h__

#include "Gr.h"
#include <stdio.h>



class GrFileReader;
class GrFix;
class GrString;



class GrOb {
    
public:
    GrOb() noexcept {}
    virtual ~GrOb() noexcept {}
    
    virtual const char *className() const noexcept { return "GrOb"; }
    
    bool isClass(const char *name) const noexcept {
        return !name ? false : strcmp(className(), name) == 0;
    }

    virtual void print(FILE *stream = stdout) const {
        fprintf(stream, "%s\n", className());
    }

    virtual gr_err_t setParam(const GrString &name, const GrString &value) noexcept { return Gr::SUCCESS; }
    
    virtual gr_err_t receiveMessage(const char *message, void *ref) noexcept { return Gr::SUCCESS; }
    
    virtual gr_err_t fileReaderAction(GrFileReader *reader) { return fileReaderSetValue(reader); }
    virtual gr_err_t fileReaderSetValue(GrFileReader *reader) noexcept { return Gr::ERR_OB_SET_VALUE_UNDEFINED; }
    virtual gr_err_t fileReaderNewObject(GrFileReader *reader) noexcept { return Gr::SUCCESS; }
};


#endif  /* __GrOb_h__ */
