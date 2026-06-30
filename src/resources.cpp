#include "resources.hpp"

#include <userver/components/component_config.hpp>
#include <userver/yaml_config/merge_schemas.hpp>
#include <fstream>
#include <sstream>
#include <filesystem>

namespace upastebin {

ResourcesHandler::ResourcesHandler(
    const userver::components::ComponentConfig& config,
    const userver::components::ComponentContext& context)
    : HttpHandlerBase(config, context) {
  resources_dir_ = config["resources-dir"].As<std::string>("/var/www");
}

std::string ResourcesHandler::HandleRequestThrow(
    const userver::server::http::HttpRequest& request,
    userver::server::request::RequestContext&) const {
  auto subpath = request.GetPathArg("subpath");

  if (subpath.find("..") != std::string::npos || subpath.empty() ||
      subpath[0] == '/') {
    request.GetHttpResponse().SetStatus(userver::server::http::HttpStatus::kBadRequest);
    return "Invalid path";
  }

  std::filesystem::path resources_base(resources_dir_);
  std::filesystem::path requested_file = resources_base / subpath;

  std::filesystem::path canonical_file;
  try {
    canonical_file = std::filesystem::canonical(requested_file);
  } catch (const std::filesystem::filesystem_error&) {
    request.GetHttpResponse().SetStatusNotFound();
    return {};
  }

  if (canonical_file.string().find(resources_base.string()) != 0) {
    request.GetHttpResponse().SetStatusNotFound();
    return {};
  }

  std::ifstream file(canonical_file);
  if (!file.is_open()) {
    request.GetHttpResponse().SetStatusNotFound();
    return {};
  }

  std::stringstream buffer;
  buffer << file.rdbuf();
  return buffer.str();
}

userver::yaml_config::Schema ResourcesHandler::GetStaticConfigSchema() {
  return userver::yaml_config::MergeSchemas<HttpHandlerBase>(R"(
type: object
properties:
  resources-dir:
    type: string
    default: /var/www
)");
}

}  // namespace upastebin
