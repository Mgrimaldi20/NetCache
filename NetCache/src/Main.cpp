#include <iostream>
#include <print>
#include <charconv>
#include <string_view>
#include <system_error>
#include <memory>
#include <exception>
#include <vector>
#include <functional>
#include <thread>
#include <ranges>
#include <filesystem>

#include "framework/log/Log.h"
#include "framework/log/driver/Driver.h"
#include "framework/log/entry/Entry.h"
#include "framework/log/sink/console/ConsoleSink.h"
#include "framework/log/sink/file/FileSink.h"
#include "framework/log/formatter/config/FormatterConfig.h"
#include "framework/log/formatter/text/basic/BasicTextFormatter.h"
#include "framework/log/policy/level/LevelPolicy.h"
#include "framework/log/policy/trace/StacktracePolicy.h"
#include "framework/log/policy/trace/SourceLocationPolicy.h"

#include "framework/CmdDispatcher.h"
#include "framework/CvarSystem.h"

#include "application/protocol/Response.h"
#include "application/protocol/ProtocolFactoryImpl.h"

#include "application/cache/Cache.h"

#include "application/cmd/handlers/GetCmd.h"
#include "application/cmd/handlers/SetCmd.h"
#include "application/cmd/handlers/DelCmd.h"

#include "network/Server.h"
#include "network/Asio.h"

#ifndef NETCACHE_SOURCE_DIR
#define NETCACHE_SOURCE_DIR __FILE__
#endif

constexpr asio::ip::port_type NET_DEFAULT_PORT = 5001;
constexpr unsigned int NET_DEFAULT_THREADS = 2;

static asio::ip::port_type serverport = NET_DEFAULT_PORT;

static bool ValidateOptions(int argc, char **argv);

int main(int argc, char **argv)
{
	try
	{
		if (!ValidateOptions(argc, argv))
			return 1;

		std::shared_ptr<Policy> levelpolicy = std::make_shared<LevelPolicy>(Entry::Level::Debug);
		std::shared_ptr<Policy> stracepolicy = std::make_shared<StacktracePolicy>(Entry::Level::Fatal);
		std::shared_ptr<Policy> slpolicy = std::make_shared<SourceLocationPolicy>(Entry::Level::Debug);

		FormatterConfig fmtcfg
		{
			.srcroot = std::filesystem::path(NETCACHE_SOURCE_DIR).parent_path()
		};

		std::shared_ptr<Log> log = std::make_shared<Log>(
			"NetCache",
			std::make_shared<Driver>(
				"NetCacheMainLogDriver",
				std::make_unique<ConsoleSink>(
					std::make_unique<BasicTextFormatter>(fmtcfg),
					levelpolicy,
					stracepolicy,
					slpolicy
				),
				std::make_unique<FileSink>(
					"logs/NetCache.log",
					std::make_unique<BasicTextFormatter>(fmtcfg),
					levelpolicy,
					stracepolicy,
					slpolicy
				)
			)
		);

		std::unique_ptr<CvarSystem> cvarsystem = std::make_unique<CvarSystem>("config/config.cfg", log, false);

		const unsigned int numthreads = []()
		{
			auto count = std::thread::hardware_concurrency();
			return (count == 0) ? NET_DEFAULT_THREADS : count;
		}();

		if (numthreads == NET_DEFAULT_THREADS)
		{
			log->Warn(
				"The number of threads avaliable is equal to the default number [{}]. "
				"If this is not correct, you may wish to restart NetCache as the correct number of system threads "
				"have not been detected. If this is correct, then you may ignore this warning",
				NET_DEFAULT_THREADS
			);
		}

		std::unique_ptr<CmdDispatcher> dispatcher = std::make_unique<CmdDispatcher>(
			log,
			[] { return Response().Status(Response::StatusCode::InvalidCommand).Build(); },
			[] { return Response().Status(Response::StatusCode::InvalidRequest).Build(); },
			[] { return Response().Status(Response::StatusCode::InternalError).Build(); }
		);

		std::unique_ptr<Cache> cache = std::make_unique<Cache>(log, numthreads);

		dispatcher->Register(
			std::pair{ "\x1", GetCmd(*cache) },
			std::pair{ "\x2", SetCmd(*cache) },
			std::pair{ "\x3", DelCmd(*cache) }
		);

		log->Info("Registered protocol commands in the CmdSystem");

		std::unique_ptr<ProtocolFactory> protofactory = std::make_unique<ProtocolFactoryImpl>(log);

		asio::thread_pool pool(numthreads);
		log->Info("Created worker thread pool with: {} threads", numthreads);

		Server server(serverport, pool, std::move(protofactory), std::move(dispatcher), log);

		log->Info("Started NetCache");

		pool.join();

		log->Info("NetCache server is exiting...");
	}

	catch (const std::exception &e)
	{
		std::println(std::cerr, "{} :: Fatal Exception :: {}", typeid(e).name(), e.what());
		return 1;
	}

	return 0;
}

bool ValidateOptions(int argc, char **argv)
{
	for (int i=1; i<argc; i++)
	{
		if (argv[i][0] != '-')
			continue;

		switch (argv[i][1])
		{
			case 'p':
			{
				std::string_view portstr(argv[i] + 2);

				if (portstr.empty() || portstr[0] != ':')
				{
					std::println("Invalid port number command line format: {}", argv[i]);
					return false;
				}

				std::from_chars_result result = std::from_chars(
					portstr.data() + 1,
					portstr.data() + portstr.size(),
					serverport
				);

				if (result.ec != std::errc())
				{
					std::println("Invalid port number: {}", portstr.substr(1));
					return false;
				}

				std::println("Server port set to: {}", serverport);

				break;
			}

			case '?':
				std::println("\nUsage:\n");
				std::println("NetCache [-p:<port>] [-?]");
				std::println("------------------------------------------------------------");
				std::println("-p:<port>              Specify the port number of the server");
				std::println("-?                     Prints out this help message and exit");

				return false;

			default:
				std::println("Unknown command line options flag: {}", argv[i]);
				return false;
		}
	}

	return true;
}
