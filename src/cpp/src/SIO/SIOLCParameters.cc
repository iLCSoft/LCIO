#include "SIO/SIOLCParameters.h"

// -- sio headers
#include <sio/io_device.h>
#include <sio/version.h>

namespace SIO {
    
  void SIOLCParameters::read( sio::read_device &device, EVENT::LCParameters& params, sio::version_type vers ) {
    int nIntParameters ;
    SIO_DATA( device , &nIntParameters , 1 ) ;
    for(int i=0; i< nIntParameters ; i++ ) {
      std::string key;
      SIO_SDATA( device,  key ) ; 
      EVENT::IntVec intVec ;
      SIO_SDATA( device, intVec ) ;
      params.setValues( key , intVec ) ;
    }
    int nFloatParameters ;
    SIO_DATA( device , &nFloatParameters , 1 ) ;
    for(int i=0; i< nFloatParameters ; i++ ) {
      std::string key;
      SIO_SDATA( device,  key ) ; 
      EVENT::FloatVec floatVec ;
      SIO_SDATA( device, floatVec ) ;
      params.setValues( key , floatVec ) ;
    }
    if( vers > SIO_VERSION_ENCODE( 2, 16 )   ) {

      int nDoubleParameters ;
      SIO_DATA( device , &nDoubleParameters , 1 ) ;
      for(int i=0; i< nDoubleParameters ; i++ ) {
	std::string key;
	SIO_SDATA( device,  key ) ;
	EVENT::DoubleVec doubleVec ;
	SIO_SDATA( device, doubleVec ) ;
	params.setValues( key , doubleVec ) ;
      }
    }
    int nStringParameters ;
    SIO_DATA( device , &nStringParameters , 1 ) ;
    for(int i=0; i< nStringParameters ; i++ ) {
      std::string key;
      SIO_SDATA( device,  key ) ; 
      EVENT::StringVec stringVec ;
      SIO_SDATA( device, stringVec ) ;
      params.setValues( key , stringVec ) ;
    }
  }
    
  void SIOLCParameters::write( sio::write_device &device, const EVENT::LCParameters& params ) {
    EVENT::StringVec intKeys ;
    int nIntParameters = params.getIntKeys( intKeys ).size() ;
    SIO_DATA( device , &nIntParameters , 1 ) ;
    for(int i=0; i< nIntParameters ; i++ ) {
      EVENT::IntVec intVec ;
      params.getIntVals(  intKeys[i], intVec ) ;
      SIO_SDATA( device, intKeys[i] ) ;
      SIO_SDATA( device, intVec ) ;
    }
    EVENT::StringVec floatKeys ;
    int nFloatParameters = params.getFloatKeys( floatKeys ).size() ;
    SIO_DATA( device , &nFloatParameters , 1 ) ;
    for(int i=0; i< nFloatParameters ; i++ ) {
      EVENT::FloatVec floatVec ;
      params.getFloatVals(  floatKeys[i], floatVec ) ;
      SIO_SDATA( device, floatKeys[i] ) ;
      SIO_SDATA( device, floatVec ) ;
    }
    EVENT::StringVec doubleKeys ;
    int nDoubleParameters = params.getDoubleKeys( doubleKeys ).size() ;
    SIO_DATA( device , &nDoubleParameters , 1 ) ;
    for(int i=0; i< nDoubleParameters ; i++ ) {
      EVENT::DoubleVec doubleVec ;
      params.getDoubleVals(  doubleKeys[i], doubleVec ) ;
      SIO_SDATA( device, doubleKeys[i]  ) ;
      SIO_SDATA( device, doubleVec ) ;
    }
    EVENT::StringVec stringKeys ;
    int nStringParameters = params.getStringKeys( stringKeys ).size() ;
    SIO_DATA( device , &nStringParameters , 1 ) ;
    for(int i=0; i< nStringParameters ; i++ ){
      EVENT::StringVec stringVec ;
      params.getStringVals(  stringKeys[i], stringVec ) ;
      SIO_SDATA( device, stringKeys[i] ) ;
      SIO_SDATA( device, stringVec ) ;
    }
  }
  
} // namespace
