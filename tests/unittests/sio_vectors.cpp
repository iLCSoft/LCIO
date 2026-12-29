#include "SIO/SIOLCParameters.h"
#include "SIO/SIOLCVecHandler.h"

#include <catch2/catch_test_macros.hpp>
#include <sio/io_device.h>
#include <sio/version.h>

TEST_CASE("SIO preserves populated and empty parameter vectors", "[SIO]") {
  const EVENT::IntVec ints{-7, 0, 42};
  const EVENT::FloatVec floats{1.25f, -2.5f};
  const EVENT::DoubleVec doubles{1.0 / 3.0, -4.5};
  const EVENT::StringVec strings{"one", "", "three"};
  IMPL::LCParametersImpl input;
  input.setValues("counts", ints);
  input.setValues("empty", EVENT::IntVec{});
  input.setValues("weights", floats);
  input.setValues("times", doubles);
  input.setValues("labels", strings);

  sio::write_device writer{sio::buffer(256)};
  SIO::SIOLCParameters::write(writer, input);
  const auto buffer = writer.take_buffer();
  sio::read_device reader{buffer.span()};
  IMPL::LCParametersImpl output;
  SIO::SIOLCParameters::read(reader, output, SIO_VERSION_ENCODE(2, 17));

  EVENT::IntVec counts;
  EVENT::FloatVec weights;
  EVENT::DoubleVec times;
  EVENT::StringVec labels, keys;
  REQUIRE(output.getIntKeys(keys) == EVENT::StringVec{"counts", "empty"});
  REQUIRE(output.getNInt("empty") == 0);
  REQUIRE(output.getIntVals("counts", counts) == ints);
  REQUIRE(output.getFloatVals("weights", weights) == floats);
  REQUIRE(output.getDoubleVals("times", times) == doubles);
  REQUIRE(output.getStringVals("labels", labels) == strings);
  REQUIRE(reader.position() == writer.position());
}

TEST_CASE("SIO reads string parameters before doubles were introduced", "[SIO]") {
  sio::write_device writer{sio::buffer(64)};
  writer.data(0); // no integer keys
  writer.data(0); // no float keys
  writer.data(1); // one string key
  writer.data(std::string("labels"));
  writer.data(2);
  writer.data(std::string("first"));
  writer.data(std::string("second"));

  const auto buffer = writer.take_buffer();
  sio::read_device reader{buffer.span()};
  IMPL::LCParametersImpl output;
  SIO::SIOLCParameters::read(reader, output, SIO_VERSION_ENCODE(2, 16));
  EVENT::StringVec labels;
  REQUIRE(output.getStringVals("labels", labels) ==
          EVENT::StringVec{"first", "second"});
  REQUIRE(reader.position() == writer.position());
}

TEST_CASE("SIO preserves LCStrVec contents and pointer tag", "[SIO]") {
  SIO::SIOStrVecHandler handler;
  EVENT::LCStrVec input, output;
  input.assign({"first", "", "last"});
  sio::write_device writer{sio::buffer(64)};
  handler.write(writer, &input);
  auto *reference = &input;
  SIO_PNTR(writer, &reference);
  writer.pointer_relocation();

  const auto buffer = writer.take_buffer();
  sio::read_device reader{buffer.span()};
  handler.read(reader, &output, SIO_VERSION_ENCODE(2, 17));
  SIO_PNTR(reader, &reference);
  reader.pointer_relocation();
  REQUIRE(reference == &output);
  REQUIRE(output == input);
  REQUIRE(reader.position() == writer.position());
}
