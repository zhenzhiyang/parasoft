<?xml version="1.0"?>
<!-- DISABLE_SEPARATE_VM_EXECUTION -->

<xsl:stylesheet version="1.1" xmlns:xsl="http://www.w3.org/1999/XSL/Transform" xmlns:saxon="http://icl.com/saxon" xmlns:graph="graph" xmlns:textutil="textutil" xmlns:authors="authors" xmlns:results="results" xmlns:execdetails="execdetails" extension-element-prefixes="saxon">

    <!--xsl:include href="res_init.xsl" /-->
	<xsl:param name="base_font">Arial</xsl:param>
	
	<xsl:param name="header_font_size">32px</xsl:param>
	<xsl:param name="small_header_font_size">18px</xsl:param>
	<xsl:param name="base_font_size">12px</xsl:param>
	<xsl:param name="time_font_size">11px</xsl:param>
	
    <xsl:param name="authors_ignorecase">false</xsl:param>
    <xsl:param name="report_type">disk_report</xsl:param>
    <xsl:param name="report_format_mode">html</xsl:param>
    <xsl:param name="breakingThreshold">10000</xsl:param>
    <xsl:param name="breakingSize">4000</xsl:param>
    <xsl:param name="test_params"></xsl:param>
    <xsl:param name="test_config_name"></xsl:param>
    <xsl:param name="test_config_origin"></xsl:param>
    <xsl:param name="exec_cvg_details_type"/>
    <xsl:param name="RES_BACK_TO_TOP"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST"> </xsl:param>
    <xsl:param name="RES_TASKS_BY_AUTHOR"> </xsl:param>
    <xsl:param name="RES_PARAMETER_UNKNOWN"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NO_RESOURCES_FOUND"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REPORT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RUN_TIME"> </xsl:param>
	<xsl:param name="RES_PARAMETER_TCM_REPORT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TCM_MANAGER_REPORT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_THROWS_EXCEPTION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_VIOLATION_POINT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_VIOLATION_CAUSE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PATH_ELEMENT_ANNOTATION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_BUG_DETECTIVE_LEGEND"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CRITICAL_DATA_FLOW"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ACCOMPLISH_ALL_TASKS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DONT_PERFORM_TASKS"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_ACCOMPLISH_ALL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DONT_PERFORM"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_GOAL_NO_MORE_THAN"> </xsl:param>
    <xsl:param name="RES_PARAMETER_GOAL_BY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_GOAL_NO"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_GOAL_CS_VIOLATIONS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DELTA_TOTAL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_GOAL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ERROR"> </xsl:param>
    <xsl:param name="RES_PARAMETER_INVALID_SYMBOLS_DURING_ESTIMATION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NOT_SUPPORTED_SYMBOLS_DURING_ESTIMATION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_LEGEND"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CONTEXT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NO_ESTIMABLE_CONTEXT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_EXECUTION_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_GENERATION_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CODING_STANDARDS_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FUNCTIONAL_TESTS_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CHANGE_IMPACTS_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_BUILD_ERRORS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_GOALS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_GOAL_NAME"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_METRICS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CODEREVIEW"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CREATED_REVIEWS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NEW_REVIEWS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PENDING_REVIEWS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PENDING_ISSUES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_MONITOR_REVIEWS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_UNDEFINED_AUTHORS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_UNMATCHED_PATHS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CR_CREATED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CR_NEW"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CR_PENDING_REVIEWS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CR_PENDING_ISSUES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CR_MONITORED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CODING_STANDARDS"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_SUPPRESSIONS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PUSH_BUTTON_INFO"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REASON"> </xsl:param>
    <xsl:param name="RES_PARAMETER_OS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REPORTIMNG_SYSTEM"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PARASOFT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_COVERAGE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NO_TEST_CASES_GENERATED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_CASES_PER_AUTHOR"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NEW_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_FILES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CHECKED_FILES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SUPPRESSED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FAILURE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXCEPTION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DATE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NOT_AVAILABLE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RESOURCES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SYMBOLS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_BY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_COVERAGE_SUMMARY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DETAILED_COVERAGE_REPORT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_STANDARDS_TESTED_FILES_DETAILS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXECUTED_TESTS_DETAILS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXPAND_ALL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_COLLAPSE_ALL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_TASKS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_CHANGES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH"> </xsl:param>
    <xsl:param name="RES_PARAMETER_IMPUTS_OUTPUTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_VERIFIED_BY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_CASE"> </xsl:param> 
    <xsl:param name="RES_PARAMETER_TEST_CASES_LOWERCASE"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_TEST_CASE_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CAUSED_BY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RECOMMENDED"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_RECOMMENDED_TASKS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_RECOMMENDED_NO_INITIAL_SLASH"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_AUTHOR"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_GENERATION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_EXECUTION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PROJECT_NAME"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TASKS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CHANGES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TASKS_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TASK_LOWERCASE"> </xsl:param>          
    <xsl:param name="RES_PARAMETER_SUPP"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PER"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_FILES"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_CHECKED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_LINES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL"> </xsl:param>    
    <xsl:param name="RES_PARAMETER_SEVERITY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SEVERITY_1"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SEVERITY_2"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SEVERITY_3"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SEVERITY_4"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SEVERITY_5"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CATEGORY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_QFIX"> </xsl:param>
    <xsl:param name="RES_PARAMETER_LONG_DESCRIPTION1"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PERCENTAGE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TESTED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CLASSES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXECUTED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PASSED_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FAILED_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ERROR_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PASSED_TEST_CASES_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FAILED_TEST_CASES_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ERROR_TEST_CASES_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_METHODS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_BY_CATEGORY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_BY_SEVERITY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DISTRIBUTION_TOTAL"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DISTRIBUTION_RECOMMENDED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_PROJECT_NAME"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXECUTED_TEST_CASES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REVIEW_UNIT_TEST_OUTCOMES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_PROJECT_NAME_DESC"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FUNCTIONAL_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_PROVISIONING_ACTIONS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CHANGE_IMPACT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_SUITE_SUMMARY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ACTION_SUITE_SUMMARY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ASSET_SUMMARY"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NAME"> </xsl:param>
    <xsl:param name="RES_PARAMETER_IMPACTED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ERRORS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_FAILED_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_CHANGED_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SUCCESSFUL_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_UNCHANGED_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_TESTS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TOTAL_ASSETS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SUCCESS_PERCENT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_IMPACT_PERCENT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_NAME2"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SUCCEEDED"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DETAILED_ERROR_MESSAGE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_DETAILED_ERROR_MESSAGE_LOWERCASE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_MESSAGE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TRAFFIC_LOG"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REQUEST"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RESPONSE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_EXECUTION_TIME"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TRAFFIC_VIEWER"> </xsl:param>
    <xsl:param name="RES_PARAMETER_VIEW_TRAFFIC"> </xsl:param>
    <xsl:param name="RES_PARAMETER_TEST_TRAFFIC"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RESULT_NA"> </xsl:param>
    <xsl:param name="RES_PARAMETER_MEMORY_LEAK_SUMMARY"> </xsl:param>
    <xsl:param name="RES_ALLOCATION_STACK_TRACE"> </xsl:param>
    <xsl:param name="RES_DEALLOCATION_STACK_TRACE"> </xsl:param>
    <xsl:param name="RES_PARAMETER_RESULTS_FROM"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ACTIVE_RULES"> </xsl:param>
    <xsl:param name="RES_PARAMETER_ELLIPSIS"> </xsl:param>
    <xsl:param name="RES_NO_METRICS"> </xsl:param>
    <xsl:param name="RES_PARAMETER_REVISION"> </xsl:param>
    <xsl:param name="RES_PARAMETER_COMMENT"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SCREENSHOT_VIEWER"> </xsl:param>
    <xsl:param name="RES_PARAMETER_SCREENSHOTS"> </xsl:param>
    
    <xsl:param name="output_dir"/>    
    <xsl:param name="send_links_only_mode"></xsl:param>    
    <xsl:variable name="links">links</xsl:variable>
    <xsl:variable name="trends">trends</xsl:variable>
    
    <xsl:param name="rules_dir_path"/>
    <xsl:param name="suppr_msgs">false</xsl:param>
    <xsl:param name="dev_errors">false</xsl:param>
    <xsl:param name="dev_reports">true</xsl:param>
    <xsl:param name="show_active_rules">false</xsl:param>
    <xsl:param name="generate_graphs">false</xsl:param>
    <xsl:param name="associations">false</xsl:param>
    <xsl:param name="test_cases_details">false</xsl:param>
    <xsl:param name="process_quick_fixes">true</xsl:param>
    <xsl:param name="dev_reports_prefix"></xsl:param>
    <xsl:param name="tcm_dev_reports_prefix"></xsl:param>
    <xsl:param name="tcm_server"/>
    <xsl:param name="tcm_publish">false</xsl:param>    
    <xsl:param name="tcm_report_url"/>
    <xsl:param name="tcm_dev_report_url"/>
    <xsl:param name="exec_cvg_details">false</xsl:param>
    <xsl:param name="attachments">false</xsl:param>
    <xsl:param name="cvg_html"></xsl:param>
    <xsl:param name="test_suites_only">true</xsl:param>
    <xsl:param name="failed_tests_only">false</xsl:param>
    <xsl:param name="report.setup.problems">top</xsl:param>
    <xsl:param name="authors_details">true</xsl:param>
    <xsl:param name="contexts_details">false</xsl:param>

    <xsl:param name="header_img"/>
    <xsl:param name="header_exp_img"/>
    <xsl:param name="header_logo_img"/>
    <xsl:param name="footer_img"/>
    <xsl:param name="footer_exp_img"/>            
    <xsl:variable name="disk_report">disk_report</xsl:variable> 
    <xsl:variable name="tcm_report">tcm_report</xsl:variable>   
    <xsl:variable name="email_report">email_report</xsl:variable>
    <xsl:variable name="nbsp" select="concat('&amp;','nbsp;')" saxon:assignable="yes"/>
    <xsl:variable name="copy" select="concat('&amp;','copy;')" saxon:assignable="yes"/>    
    <xsl:variable name="reg" select="concat('&amp;','reg;')"/>
    <xsl:variable name="qt">"</xsl:variable>
    <xsl:param name="width">100%</xsl:param>
    <xsl:param name="authors_width">75%</xsl:param>
    <xsl:variable name="cs_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="cs_bdrcolor">#CBCBCB</xsl:variable>
    <xsl:variable name="func_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="func_bdrcolor">#CBCBCB</xsl:variable>
    <xsl:variable name="exec_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="exec_bdrcolor">#CBCBCB</xsl:variable>    
    <xsl:variable name="berr_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="berr_bdrcolor">#CBCBCB</xsl:variable>
    <xsl:variable name="cr_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="cr_bdrcolor">#CBCBCB</xsl:variable>
    <xsl:variable name="goals_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="goals_bdrcolor">#CBCBCB</xsl:variable>
    <xsl:variable name="statistics_bcolor">#F3F3F3</xsl:variable>
    <xsl:variable name="statistics_bdrcolor">#CBCBCB</xsl:variable>             
    <xsl:variable name="blueborder_color">#A0CAEC</xsl:variable>
    <xsl:variable name="body_color">#E7F0F5</xsl:variable>
    <xsl:variable name="expand_color">#000000</xsl:variable>
    <xsl:variable name="footer_color">#1D488D</xsl:variable>
    <xsl:variable name="FA_cause_message_color">#1569C7</xsl:variable>
    <xsl:variable name="FA_point_message_color">#B71C1C</xsl:variable>
    <xsl:variable name="FA_comment_message_color">green</xsl:variable>    

	<xsl:variable name="headerblue_color">#3965A6</xsl:variable>
    <xsl:variable name="red_color">#990000</xsl:variable>
    <xsl:variable name="goldenrod_color">#DAA520</xsl:variable>
    <xsl:variable name="blue_color">#000099</xsl:variable>
    <xsl:variable name="green_color">#008040</xsl:variable>
    
    <xsl:variable name="tc_bcolor">#f1f1f1</xsl:variable>
    <xsl:variable name="tc_failed">red</xsl:variable>
    <xsl:variable name="tc_passed">green</xsl:variable>
    
    <xsl:variable name="metrics_pdf_columns">7</xsl:variable>
    
    <xsl:variable name="styles">
    BODY,P,OL,TD,pre{font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;}
    A:link {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-style: normal;color: #990000;text-decoration: none;}
    A:active {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-style: normal;color: #990000;text-decoration: none;}
    A:visited {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-style: normal;color: #999999;text-decoration: none;}
    A:hover {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-style: normal;color: #990000;text-decoration: underline;}
    A.gray_link:link {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_link:active {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_link:visited {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_link:hover {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: underline;}
    A.red_link:link {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #990000;text-decoration: none;}
    A.red_link:active {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #990000;text-decoration: none;}
    A.red_link:visited {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #990000;text-decoration: none;}
    A.red_link:hover {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #990000;text-decoration: underline;}
    A.green_link:link {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #008040;text-decoration: none;}
    A.green_link:active {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #008040;text-decoration: none;}
    A.green_link:visited {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #008040;text-decoration: none;}
    A.green_link:hover {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #008040;text-decoration: underline;}
    A.black_link:link {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #000000;text-decoration: none;}
    A.black_link:active {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #000000;text-decoration: none;}
    A.black_link:visited {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #000000;text-decoration: none;}
    A.black_link:hover {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #000000;text-decoration: underline;}
    
    A.blue_link:link {font-family: Arial;font-size: <xsl:value-of select="$base_font_size"/>;color: #427fb6;text-decoration: none;}
    A.blue_link:active {font-family: Arial;font-size: <xsl:value-of select="$base_font_size"/>;color: #427fb6;text-decoration: none;}
    A.blue_link:visited {font-family: Arial;font-size: <xsl:value-of select="$base_font_size"/>;color: #427fb6;text-decoration: none;}
    A.blue_link:hover {font-family: Arial;font-size: <xsl:value-of select="$base_font_size"/>;color: #427fb6;text-decoration: underline;}
    
    A.gray_red_link:link {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_red_link:active {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_red_link:visited {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.gray_red_link:hover {font-family: <xsl:value-of select="$base_font"/>;font-size: <xsl:value-of select="$base_font_size"/>;color: #666666;text-decoration: none;}
    A.exec_toggle_table:link {font-style:normal;text-decoration: none; color: #000000;}
    A.exec_toggle_table:active {font-style:normal;text-decoration: none; color: #000000;}
    A.exec_toggle_table:visited {font-style:normal;text-decoration: none; color: #000000;}
    A.exec_toggle_table:hover {font-style:normal;text-decoration: none; color: #000000;}
    DIV.suite_details{margin-left: 40px; padding: 10px; border: 2px solid #99aaaa;}
    DIV.test_comment{color:#666666;}
    DIV.header{font-size: <xsl:value-of select="$header_font_size"/>; FONT-FAMILY: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif; COLOR: #427fb6 }
    DIV.small_header{font-size: <xsl:value-of select="$small_header_font_size"/>; FONT-FAMILY: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif; COLOR: #427fb6 }    
    FONT.gray {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #999999;}    
    FONT.gray2, FONT.gray_red {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #666666;}
    FONT.white {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #FFFFFF;}
    FONT.time {font-size: <xsl:value-of select="$time_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #000000;}
    FONT.black {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;}
    FONT.red {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #990000;}
    FONT.red2 {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #990000; text-decoration: underline;}
    FONT.blue {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #427fb6;}
    FONT.green {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #008040;}
    FONT.orange {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #F69500;}
    FONT.goldenrod {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #DAA520;}    
    FONT.small {font-size: 3px;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #cccccc;}
    IMG.screenshot{float:left; margin-right: 20px; border:1px solid black;}
    SELECT.cs_authors {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;}  
    SELECT.ju_authors {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;}  
    SPAN.toggle_button{width: 16px; padding-right: 2px; display: inline-block;} 
    TABLE.details {border: 0px; padding-bottom: 0px; padding-top: 0px; padding-right: 0px; padding-left: 12px}
    TBODY.details {border: 0px; padding-bottom: 0px; padding-top: 0px; padding-right: 0px; padding-left: 12px}
    TD.associations{vertical-align: top;}
    TD.collapse_controls{text-align:right;}
    TD.cs_authors{font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;border: 1px; bordercolor: #d9c8ac;}
    TD.error{background-color:#ffeeee}
    TD.errorsingleborder{background-color:#ffeeee;border:1px solid <xsl:value-of select="$cs_bdrcolor"/>}
    TD.singleborder{ border:1px solid <xsl:value-of select="$cs_bdrcolor"/>}
    TABLE.header{background-color:#FFFFFF}
    TABLE.singleborder{ border:1px solid <xsl:value-of select="$cs_bdrcolor"/>}
    TABLE.doubleborder{ border:2px solid <xsl:value-of select="$cs_bdrcolor"/>}     
    TABLE.singleborder_blue{ border:2px solid #427fb6}
    TD.fixed_width{width: 150px;}
    TD.no_error{}
    TD.tc_statistic {font-weight: bold;text-align: right;}
    TD.tc_statistic_ds {font-weight: bold;text-align: right;}
    TD.suite_details{padding:2px; }
    UL.metrics {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000; list-style-type: none; margin: 0; padding-left:12px;}
    UL.root {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000; list-style-type: none; margin: 0; padding-left:0px; margin-left:3px;}
    UL {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000; list-style-type: none; margin: 0; padding-left:0px; margin-left:12px;}
    LI {font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000; list-style-type: none; margin: 0; padding-left: 0px;}
    #foldheader{cursor:pointer;cursor:hand ;}
    #cs_foldheader{cursor:pointer;cursor:hand ;}
    #cr_foldheader{cursor:pointer;cursor:hand ;}
    #metrics_foldheader{cursor:pointer;cursor:hand ;}
    #cov_foldheader{cursor:pointer;cursor:hand ;}
    #paramsHeader {word-break:break-all;overflow: auto; padding: 3px;}
    </xsl:variable>
    
    <xsl:variable name="styles_pdf">   	
   		<PDF_STYLE attr="div" name="header" font-size="18pt" font-family="Arial" color="#427fb6"/>
    	<PDF_STYLE attr="div" name="small_header" font-size="11pt" font-family="Arial" color="#427fb6"/>
    	<PDF_STYLE attr="div" name="white" font-size="$base_font_size" font-family="Arial" color="#FFFFFF"/>
    	<PDF_STYLE attr="font" name="black" font-size="$base_font_size" font-family="Arial" color="#000000"/>
    	<PDF_STYLE attr="font" name="red" font-size="$base_font_size" font-family="Arial" color="#990000"/>
    	<PDF_STYLE attr="font" name="gray" font-size="$base_font_size" font-family="Arial" color="#999999"/>
    	<PDF_STYLE attr="font" name="green" font-size="$base_font_size" font-family="Arial" color="#008040"/>
    	<PDF_STYLE attr="font" name="goldenrod" font-size="$base_font_size" font-family="Arial" color="#DAA520"/>
    	<PDF_STYLE attr="font" name="blue" font-size="$base_font_size" font-family="Arial" color="#427fb6"/>
    	<PDF_STYLE attr="font" name="orange" font-size="$base_font_size" font-family="Arial" color="#F69500"/>
    	<PDF_STYLE attr="font" name="small" font-size="3px" font-family="Arial" color="#cccccc"/>
    	<PDF_STYLE attr="table" name="doubleborder" border="1"/> 
    	<PDF_STYLE attr="table" name="singleborder" border="1"/>   
    	<PDF_STYLE attr="td" name="singleborder" border="1"/>
    	<PDF_STYLE attr="td" name="errorsingleborder" border="1"/>
    	<PDF_STYLE attr="table" name="singleborder_blue" border="1"/>
    </xsl:variable>
    
    <xsl:variable name="openWin">
    var nwin;    
    function openWin (loc_to_open) {    
       if (!nwin || nwin.closed) {
          nwin = window.open(loc_to_open,'');
       } else {
          nwin.location = loc_to_open;
       }
       nwin.focus();
    }
    function openDevReport (dev_rep_name) {
       openWin('<xsl:value-of select="$tcm_dev_report_url"/>&amp;id=' + dev_rep_name);
    }
    </xsl:variable> 
    
    <xsl:variable name="init">
    <xsl:if test="($report_format_mode='html')">
    if(document.getElementById("cs_link_sev") != null) {
    document.getElementById("cs_link_sev").style.color="#990000";
    document.getElementById("cs_link_sev").style.textDecoration="underline";
    }
    if(document.getElementById("cs_link_sevtrue") != null) {
    document.getElementById("cs_link_sevtrue").style.color="#990000";
    document.getElementById("cs_link_sevtrue").style.textDecoration="underline";
    }
    </xsl:if>
    </xsl:variable> 

    <xsl:variable name="displayTree">
    var ns6=document.getElementById &amp;&amp; !document.all
    var ie4=document.all &amp;&amp; navigator.userAgent.indexOf("Opera")==-1

    function checkcontained(e)
    {
       cur=ns6 ? e.target : event.srcElement;
       
       checkFor("foldinglist", "foldheader", cur);
       checkFor("cs_foldinglist", "cs_foldheader", cur);
       checkFor("cr_foldinglist", "cr_foldheader", cur);
       checkFor("metrics_foldinglist", "metrics_foldheader", cur);
       checkFor("cov_foldinglist", "cov_foldheader", cur);
    }
    
    function checkFor(foldinglist, foldheader, cur)
    {
        var iscontained=0;
        i = 0;
        if (cur.id==foldheader) {
           iscontained=1;
        } 
        while (ns6 &amp;&amp; cur.parentNode || (ie4 &amp;&amp; cur.parentElement)) {
             if (cur.id==foldheader||cur.id==foldinglist){
                iscontained=(cur.id==foldheader)? 1 : 0;
                break;
             }
             cur=ns6? cur.parentNode : cur.parentElement;
        }

        if (iscontained) {
           var foldercontent=ns6? cur.nextSibling.nextSibling : cur.all.tags("UL")[0];
           if (foldercontent.style.display=="none"){
               foldercontent.style.display="";
           } else {
               foldercontent.style.display="none";
           }
        }    
    }
    function expandCSDetails() {
       expandCollapseAll("cs_foldinglist", true);
    }

    function collapseCSDetails() {
       expandCollapseAll("cs_foldinglist", false);
    }
    
    function expandCRDetails() {
    expandCollapseAll("cr_foldinglist", true);
    }
    
    function collapseCRDetails() {
    expandCollapseAll("cr_foldinglist", false);
    }
    
    function expandMetricsDetails() {
    expandCollapseAll("metrics_foldinglist", true);
    }
    
    function collapseMetricsDetails() {
    expandCollapseAll("metrics_foldinglist", false);
    }
    
    function expandCoverage() {
       expandCollapseAllTables("cov_table_", true);
    }

    function collapseCoverage() {
       expandCollapseAllTables("cov_table_", false);
    }
    
    function expandExecDetails() {
       expandCollapseAllTables("exec_table_", true);
    }

    function collapseExecDetails() {
       expandCollapseAllTables("exec_table_", false);
    }
    
    function expandCollapseAll(foldinglistID, collapse) 
    {
        if (document.getElementById &amp;&amp; document.createElement) {
            m = document.getElementById(foldinglistID).getElementsByTagName('ul');
            var i;
            for (i = 0; i &lt; m.length; i++) {
              if (collapse) {
                 m[i].style.display='block';
              } else {
                 m[i].style.display='none';
              }
            }
        }
    }

    if (ie4||ns6) {
       document.onclick=checkcontained;
    }

    function toggleItemsInNodeList(nodeList, itemId)
    {
         for (var i = 0; i &lt; nodeList.length; i++) {
             if (nodeList[i].id == itemId){
                 if(nodeList[i].style.display == 'none') {
                     nodeList[i].style.display = '';
                 } else {
                     nodeList[i].style.display = 'none';
                 }
              }
         }
    }

    function getTbodyPadding(tbody) {
        var td = tbody.firstElementChild.firstElementChild;
        var style = td.getAttribute('style');
        if (style != null) {
            var split = style.split(':');
            if (split != null &amp;&amp; split.length > 0 &amp;&amp; split[0] == 'padding-left') {
                var pad = split[1];
                if (pad.indexOf('px;') &gt; 0) {
                    // Need to strip px
                    pad = pad.substring(0, pad.length - 3)
                }
                return Number(pad);
            }
        }
        return -1;
    }


    function toggleTBodies(nodeList, itemId)
    {
         for (var i = 0; i &lt; nodeList.length; i++) {
             if (nodeList[i].id == itemId){
                 var tb = nodeList[i];
                 toggleTBody(nodeList[i]);
              }
         }
    }

    function toggleTBody(tb)
    {
         var expand = tb.style.display == 'none';
         expandCollapseTBody(tb, expand);
    }

    function expandCollapseTBody(tb, expand)
    {
         if(expand) {
             tb.style.display = '';
         } else {
             tb.style.display = 'none';
         }
         // Also toggle all tbody's at the same indent level as this guys children
         var padding = getTbodyPadding(tb);
         var next = tb.nextElementSibling;
         while (next) {
             if (next.nodeName.toLowerCase() == 'tbody') {
                 // if it's a leaf, just collapse
                 if (next.getAttribute('class') == 'leaf') {
                     if (!expand) {
                         next.style.display = 'none';
                     }
                     next = next.nextElementSibling;
                     continue;
                 }

                 var nextPadding = getTbodyPadding(next);
                 if (nextPadding &lt; padding) {
                     // We've gone past the children, stop expanding/collapsing.
                     break;
                 } else {
                     if(next.style.display == 'none' &amp;&amp; expand) {
                         expandCollapseTBody(next, expand)
                     } else if (next.style.display == '' &amp;&amp; !expand) {
                         expandCollapseTBody(next, expand)
                     }
                 }
             }
             next = next.nextElementSibling;
         }
    }

    function toggleExecTableVisibility(tableid)
    {
        if (document.getElementsByTagName) {
              var tables = document.getElementsByTagName('table');
              toggleItemsInNodeList(tables, tableid)
              tables = document.getElementsByTagName('tbody');
              toggleTBodies(tables, tableid)
         }
    }

    function expandCollapseAllTables(tabid, expand)
    {
        if (document.getElementsByTagName) {
            var tables = document.getElementsByTagName('table');
            for (var i = 0; i &lt; tables.length; i++) {
                if (tables[i].id.substring(0, tabid.length) == tabid){
                    if (expand == 1)
                        tables[i].style.display = '';
                    else
                        tables[i].style.display = 'none';
                }
            }
            tables = document.getElementsByTagName('tbody');
            for (var i = 0; i &lt; tables.length; i++) {
                if (tables[i].id.substring(0, tabid.length) == tabid){
                    expandCollapseTBody(tables[i], expand);
                }
            }
        }
    }
    </xsl:variable>
    
    <xsl:variable name="expandSAViolations">
    function expandViolation(headerID, violationID, startIndex)
    {
        var violation = document.getElementById(violationID);
        var m = document.getElementById(headerID).getElementsByTagName('td');

        if (violation.style.display === '') {
            violation.style.display = 'none';
            for (i = startIndex; i &lt; m.length; i++) {
                m[i].style.backgroundColor = "#FFFFFF";
            }
        }
        else{
            violation.style.display = '';
            for (i = startIndex; i &lt; m.length; i++) {
                m[i].style.backgroundColor = "#E0E0E0";
            }
        }
    }
    </xsl:variable>
    
    <xsl:variable name="sortCodingStandards">
    function sortBySeverity(urgent){
    if(urgent != null)  {
        sev=document.getElementById("cs_sevtrue");
        sev_link=document.getElementById("cs_link_sevtrue");
        sev_title=document.getElementById("cs_title_sevtrue");
    } else {
        sev=document.getElementById("cs_sev");
        sev_link=document.getElementById("cs_link_sev");
        sev_title=document.getElementById("cs_title_sev");
    }   
    if(sev != null) sev.style.display='block';
    if(sev_title != null) sev_title.style.display='block';
    if(sev_link != null) {
    sev_link.style.color="#666666";  
    sev_link.style.textDecoration="none";
    }
    if(urgent != null)  {
        cat=document.getElementById("cs_cattrue");
        cat_link=document.getElementById("cs_link_cattrue");
        cat_title=document.getElementById("cs_title_cattrue");
    } else {
        cat=document.getElementById("cs_cat");
        cat_link=document.getElementById("cs_link_cat");
        cat_title=document.getElementById("cs_title_cat");
    }   
    if(cat != null) cat.style.display='none';
    if(cat_title != null) cat_title.style.display='none';
    if(cat_link != null) {
    cat_link.style.color="#990000";
    cat_link.style.textDecoration="underline";
    }
    }
    
    function sortByCategory(urgent){
    if(urgent != null)  {
        sev=document.getElementById("cs_sevtrue");
        sev_link=document.getElementById("cs_link_sevtrue");
        sev_title=document.getElementById("cs_title_sevtrue");
    } else {
        sev=document.getElementById("cs_sev");
        sev_link=document.getElementById("cs_link_sev");
        sev_title=document.getElementById("cs_title_sev");
    }
    if(sev != null) sev.style.display='none';
    if(sev_title != null) sev_title.style.display='none';
    if(sev_link != null) { 
    sev_link.style.color="#990000";   
    sev_link.style.textDecoration="underline";
    }       
    if(urgent != null)  {
        cat=document.getElementById("cs_cattrue");
        cat_link=document.getElementById("cs_link_cattrue");
        cat_title=document.getElementById("cs_title_cattrue");
    } else {
        cat=document.getElementById("cs_cat");
        cat_link=document.getElementById("cs_link_cat");
        cat_title=document.getElementById("cs_title_cat");
    }
    if(cat != null) cat.style.display='block';
    if(cat_title != null) cat_title.style.display='block';
    if(cat_link != null) { 
    cat_link.style.color="#666666"; 
    cat_link.style.textDecoration="none";
    }
    }
    </xsl:variable>

	<xsl:variable name="encoded_header_logo_img">
       <xsl:call-template name="encoded_image_ref">
          <xsl:with-param name="src" select="($header_logo_img)"/>
          <xsl:with-param name="alt" select="($header_logo_img)"/>
       </xsl:call-template>
    </xsl:variable>
	<xsl:variable name="encoded_header_img">
       <xsl:call-template name="encoded_image_ref">
          <xsl:with-param name="src" select="($header_img)"/>
          <xsl:with-param name="alt" select="($header_img)"/>
       </xsl:call-template>
    </xsl:variable>
	<xsl:variable name="encoded_header_exp_background">
       <xsl:call-template name="encoded_background">
          <xsl:with-param name="src" select="($header_exp_img)"/>
          <xsl:with-param name="alt" select="($header_exp_img)"/>
       </xsl:call-template>
    </xsl:variable>
    
	<xsl:variable name="generateHeader">
		function generateHeader() {			
        	var header=&#34;&lt;table xmlns:textutil=&#39;textutil&#39; xmlns:authors=&#39;authors&#39; width=&#39;100%&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39;>&lt;tr>&lt;td bgcolor=&#39;#3965A6&#39; &#34;+<xsl:value-of select='($encoded_header_exp_background)'/>+&#34; width=&#39;30%&#39; align=&#39;left&#39;>&#34;+<xsl:value-of select='($encoded_header_logo_img)'/>+&#34;&lt;/td>&lt;td bgcolor=&#39;#3965A6&#39;  &#34;+<xsl:value-of select='($encoded_header_exp_background)'/>+&#34;  height=&#39;80px&#39; width=&#39;40%&#39; align=&#39;center&#39;>&#34;+<xsl:value-of select='($encoded_header_img)'/>+&#34;&lt;/td>&lt;td bgcolor=&#39;#3965A6&#39;  &#34;+<xsl:value-of select='($encoded_header_exp_background)'/>+&#34;  height=&#39;80px&#39; width=&#39;30%&#39; align=&#39;center&#39;>&lt;/td>&lt;/tr>&lt;/table>&#34;;        	
        	return header;
    	}
	</xsl:variable>
    
    <xsl:variable name="showTrafficLogWithIterations">
    function showTrafficLogWithIterations(testId, iterationCount, time) {
        var doc = window.open(&#34;&#34;,&#34;_blank&#34;,&#34;&#34;); 
        var optionsArray = new Array();
        var execTime = document.getElementById("executionTimeIterationId1_" + testId).value;
        var request = document.getElementById("requestIterationId1_" + testId).value;
        var response = document.getElementById("responseIterationId1_" + testId).value;
        for (var i = 0; i &lt; iterationCount; i++) {
            var option = (i+1);
            optionsArray.push(option);
        }
        
        doc.document.write(
            &#34;&lt;!DOCTYPE html PUBLIC &#39;-//W3C//DTD XHTML 1.0 Transitional//EN&#39; &#39;http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd&#39;&gt;&#34;+
            &#34;&lt;html xmlns=&#39;http://www.w3.org/1999/xhtml&#39;&gt;&#34;+
            &#34;&lt;head&gt;&#34;+
            &#34;&lt;title&gt;<xsl:value-of select='$RES_PARAMETER_TRAFFIC_VIEWER' />&lt;/title&gt;&#34;+
            &#34;&lt;style type=&#39;text/css&#39;&gt;&#34;+
	    &#34;&lt;!--&#34;+
	    &#34;BODY,P,OL,TD,pre{font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;}&#34;+
	    &#34;DIV.header{font-size: 32px; FONT-FAMILY: Arial, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;DIV.small_header{font-size: <xsl:value-of select="$small_header_font_size"/>; FONT-FAMILY: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;FONT.time {font-size: <xsl:value-of select="$time_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #000000; padding-left:10px;}&#34;+
	    &#34;FONT.white {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #FFFFFF;}&#34;+
	    &#34;.textArea {width:100%; height: 235px;  resize: none; border-style: none; border-color: Transparent; outline: none; padding:0px; overflow:auto;}&#34;+
	    &#34;TD.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;TD.doubleborder{ border:2px solid #CBCBCB}&#34;+
	    &#34;TABLE.header{background-color:#FFFFFF}&#34;+
	    &#34;TABLE.singleborder_blue{ border:2px solid #427fb6; height: 500px; padding-left:25px; padding-right:25px; padding-bottom:25px; padding-top:5px;}&#34;+
	    &#34;TABLE.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;TABLE.doubleborder{ border:2px solid #CBCBCB}&#34;+
            &#34;body {background-color: #E7F0F5;}&#34;+
            &#34;.messageHeader {width:100%; background-color:#ccdddd; border: solid 1px #99aaaa; text-align:center;}&#34;+
            &#34;.executionTime {width:95%; text-align:left; padding:10px;}&#34;+
            &#34;--&gt;&#34;+
            &#34;&lt;/style&gt;&#34; + 
            &#34;&lt;script type=&#39;text/javascript&#39; language=&#39;javascript&#39;&gt;&#34; +
            &#34;function setTrafficText(iterationId, execTimeStr) {&#34; +
            &#34;var testId = document.getElementById(&#39;testId&#39;).value;&#34; +
            &#34;var eTime = &#39;executionTimeIterationId&#39;;&#34; +
            &#34;var req = &#39;requestIterationId&#39;;&#34; +
            &#34;var resp = &#39;responseIterationId&#39;;&#34; +
            &#34;eTime = eTime.concat(iterationId + &#39;_&#39; + testId);&#34; + 
            &#34;req = req.concat(iterationId + &#39;_&#39; + testId);&#34; + <!-- requestIterationId2_wk:///testing/testing.tst#0000000000#0000000001#0000000002 -->
            &#34;resp = resp.concat(iterationId + &#39;_&#39; + testId);&#34; + <!-- responseIterationId2_wk:///testing/testing.tst#0000000000#0000000001#0000000002 -->
            &#34;var execTime = document.getElementById(eTime).value;&#34; +
            &#34;var execTimeString = execTimeStr + &#39;: &lt;strong&gt;&#39; + execTime + &#39;ms&lt;/strong&gt;&#39;;&#34; +
            &#34;document.getElementById(&#39;executionTime&#39;).innerHTML = execTimeString;&#34; +
            &#34;var request = document.getElementById(req).value;&#34; +
            &#34;document.getElementById(&#39;requestMessage&#39;).value = request;&#34; +
            &#34;var response = document.getElementById(resp).value;&#34; +
            &#34;document.getElementById(&#39;responseMessage&#39;).value = response&#34; +
            &#34;}&#34; +
            &#34;&lt;\/script&gt;&#34;+
            &#34;&lt;/head&gt;&#34;+
            &#34;&lt;body&gt;&#34;+
	    generateHeader() +
            &#34;&lt;table width=&#39;100%&#39; cellspacing=&#39;0&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td style=&#39;padding:5px&#39; align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;font class=&#39;time&#39;&gt;&#34;+time+&#34;&lt;/font&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;95%&#39; class=&#39;singleborder_blue&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bgcolor=&#39;#FFFFFF&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&lt;td align=&#39;center&#39; valign=&#39;top&#39;&gt;&#34;+
            &#34;&lt;table border=&#39;0&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bordercolor=&#39;#99aaaa&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td&gt;&lt;div class=&#39;header&#39; align=&#39;center&#39;&gt;<xsl:value-of select='$RES_PARAMETER_TRAFFIC_LOG'/>&lt;/div&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;table width=&#39;95%&#39; cellspacing=&#39;0&#39; cellpadding=&#39;0&#39;&gt;&#34;);
            if (iterationCount > 1) {
                doc.document.write(&#34;&lt;tr&gt;&#34;+
                &#34;&lt;td align=&#39;left&#39; &gt;&#34;+
                &#34;&lt;select align=&#39;left&#39; name=&#39;IterationCombo&#39; size=&#39;1&#39; onChange=&#39;javascript:setTrafficText(this.options[this.selectedIndex].value, &amp;#39;<xsl:value-of select='$RES_PARAMETER_EXECUTION_TIME'/>&amp;#39;);&#39;&gt;&#34;);
                for (var i = 0; i &lt; iterationCount; i++) {
                    var iterationOption = optionsArray[i];
                    doc.document.write(&#34;&lt;option value=&#39;&#34;+iterationOption+&#34;&#39;&gt;Row #&#34;+(i+1)+&#34;&lt;/option&gt;&#34;);
                }
                doc.document.write(&#34;&lt;/select&gt;&#34;+
                &#34;&lt;/td&gt;&#34;+
                &#34;&lt;/tr&gt;&#34;);
            }
	    doc.document.write(&#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
	    &#34;&lt;div class=&#39;small_header&#39;&gt;<xsl:value-of select='$RES_PARAMETER_REQUEST'/>&lt;/div&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td class=&#39;doubleborder&#39; align=&#39;center&#39;&gt;&lt;textarea class=&#39;textArea&#39; name=&#39;requestMessage&#39; id=&#39;requestMessage&#39; rows=&#39;16&#39; readOnly&gt;&#34;+request+&#34;&lt;/textarea&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
            &#34;&lt;br /&gt;&#34;+
            &#34;&lt;table width=&#39;95%&#39; cellspacing=&#39;0&#39; cellpadding=&#39;0&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;div class=&#39;small_header&#39;&gt;<xsl:value-of select='$RES_PARAMETER_RESPONSE'/>&lt;/div&gt;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;left&#39;&gt;&#34;+
            &#34;&lt;div class=&#39;executionTime&#39;&gt;<xsl:value-of select='$RES_PARAMETER_EXECUTION_TIME'/>: &lt;strong&gt;&#34;+execTime+&#34;ms&lt;/strong&gt;&lt;/div&gt;&#34;+
	    &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+	    
	    &#34;&lt;td class=&#39;doubleborder&#39; align=&#39;center&#39;&gt;&lt;textarea class=&#39;textArea&#39; name=&#39;responseMessage&#39; id=&#39;responseMessage&#39; rows=&#39;16&#39; readOnly&gt;&#34;+response+&#34;&lt;/textarea&gt;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+	    
            &#34;&lt;/table&gt;&#34;+
            &#34;&lt;br /&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;100%&#39; bgcolor=&#39;#1D488D&#39; cellpadding=&#39;10&#39; cellspacing=&#39;0&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&lt;font class=&#39;white&#39;&gt;&amp;#xA9;<xsl:value-of select='$RES_PARAMETER_PARASOFT'/>&amp;#xA0;<xsl:value-of select='($toolName)'/>&amp;#xA0;<xsl:value-of select='($toolVer)'/>&amp;#xA0;<xsl:value-of select='$RES_PARAMETER_REPORTIMNG_SYSTEM'/>&amp;#xA0;&lt;/font&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;);
            
            doc.document.write("&lt;input type='hidden' id='");
            doc.document.write("testId");
            doc.document.write("' value='" + testId + "'/&gt;");
            for (var i = 0; i &lt; iterationCount; i++) {
                doc.document.write("&lt;input type='hidden' id='");
                var reqid = "executionTimeIterationId" + (i+1) + "_" + testId;
                doc.document.write(reqid);
                doc.document.write("' value='" + document.getElementById(reqid).value + "'/&gt;");
                
                doc.document.write("&lt;input type='hidden' id='");
                var reqid = "requestIterationId" + (i+1) + "_" + testId;
                doc.document.write(reqid);
                var regExp = RegExp("'", "g") <!-- The "g" causes it to match all instances of the specified character rather than just the first. -->
                var reqString = document.getElementById(reqid).value.replace(regExp, "&amp;#39;");
                doc.document.write("' value='" + reqString + "'/&gt;");
                
                doc.document.write("&lt;input type='hidden' id='");
                var respid = "responseIterationId" + (i+1) + "_" + testId;
                doc.document.write(respid);
                var respString = document.getElementById(respid).value.replace(regExp, "&amp;#39;");
                doc.document.write("' value='" +  respString + "'/&gt;");
            }
            doc.document.write(&#34;&lt;/body&gt;&#34;+
            &#34;&lt;/html&gt;&#34;);
            doc.document.close();
    }
    </xsl:variable>
    
    <xsl:variable name="showTrafficLog">
    function showTrafficLog(reqHeaderId, reqBodyId, respHeaderId, respBodyId, time, requestTime, responseTime) {
        var doc = window.open(&#34;&#34;,&#34;_blank&#34;,&#34;&#34;);
        var requestHeader = document.getElementById(reqHeaderId).value;
        var requestBody = document.getElementById(reqBodyId).value;
        var responseHeader = document.getElementById(respHeaderId).value;
        var responseBody = document.getElementById(respBodyId).value;
        var execTime = -1;
        try {
            execTime = responseTime - requestTime; 
        } catch (e) {
        }
        if (execTime &lt; 1) {
            execTime = "&lt;1";
        }
        var request = "";
        var response = "";
        if (requestHeader != null &amp;&amp; requestHeader.length > 0) {
            request = requestHeader + "\r\n\r\n";
        }
        if (responseHeader != null &amp;&amp; responseHeader.length > 0) {
            response = responseHeader + "\r\n\r\n";
        }
        request += requestBody;
        response += responseBody;
        doc.document.write(
            &#34;&lt;!DOCTYPE html PUBLIC &#39;-//W3C//DTD XHTML 1.0 Transitional//EN&#39; &#39;http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd&#39;&gt;&#34;+
            &#34;&lt;html xmlns=&#39;http://www.w3.org/1999/xhtml&#39;&gt;&#34;+
            &#34;&lt;head&gt;&#34;+
            &#34;&lt;title&gt;<xsl:value-of select='$RES_PARAMETER_TRAFFIC_VIEWER' />&lt;/title&gt;&#34;+
            &#34;&lt;style type=&#39;text/css&#39;&gt;&#34;+
	    &#34;&lt;!--&#34;+
	    &#34;BODY,P,OL,TD,pre{font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;}&#34;+
    	    &#34;DIV.header{font-size: 32px; FONT-FAMILY: Arial, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;DIV.small_header{font-size: <xsl:value-of select="$small_header_font_size"/>; FONT-FAMILY: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;FONT.time {font-size: <xsl:value-of select="$time_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #000000; padding-left:10px;}&#34;+
	    &#34;FONT.white {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #FFFFFF;}&#34;+
	    &#34;TD.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;.textArea {width:100%; height: 235px;  resize: none; border-style: none; border-color: Transparent; outline: none; padding:0px; overflow:auto;}&#34;+
	    &#34;TD.doubleborder{ border:2px solid #CBCBCB}&#34;+
	    &#34;TABLE.header{background-color:#FFFFFF}&#34;+
	    &#34;TABLE.singleborder_blue{ border:2px solid #427fb6; height: 500px; padding-left:25px; padding-right:25px; padding-bottom:25px; padding-top:5px;}&#34;+
	    &#34;TABLE.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;TABLE.doubleborder{ border:2px solid #CBCBCB}&#34;+
            &#34;body {background-color: #E7F0F5;}&#34;+
            &#34;#detailedMessage {width:100%; height: 235px; border: solid 1px #99aaaa; padding:0px;}&#34;+
            &#34;.messageHeader {width:100%; background-color:#ccdddd; border: solid 1px #99aaaa; text-align:center;}&#34;+
            &#34;.executionTime {width:95%; text-align:left; padding:10px;}&#34;+
            &#34;--&gt;&#34;+
            &#34;&lt;/style&gt;&lt;/head&gt;&#34;+
	    &#34;&lt;body&gt;&#34;+

            generateHeader() +
            &#34;&lt;table width=&#39;100%&#39; cellspacing=&#39;0&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td style=&#39;padding:5px&#39; align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;font class=&#39;time&#39;&gt;&#34;+time+&#34;&lt;/font&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;95%&#39; class=&#39;singleborder_blue&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bgcolor=&#39;#FFFFFF&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&lt;td align=&#39;center&#39; valign=&#39;top&#39;&gt;&#34;+
            &#34;&lt;table border=&#39;0&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bordercolor=&#39;#99aaaa&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td&gt;&lt;div class=&#39;header&#39; align=&#39;center&#39;&gt;<xsl:value-of select='$RES_PARAMETER_TRAFFIC_LOG'/>&lt;/div&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;table width=&#39;95%&#39; cellspacing=&#39;0&#39; cellpadding=&#39;0&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
	    &#34;&lt;div class=&#39;small_header&#39;&gt;<xsl:value-of select='$RES_PARAMETER_REQUEST'/>&lt;/div&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td class=&#39;doubleborder&#39; align=&#39;left&#39;&gt;&lt;textarea class=&#39;textArea&#39; &gt;&#34;+request+&#34;&lt;/textarea&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;br /&gt;&#34;+
            &#34;&lt;table width=&#39;95%&#39; cellspacing=&#39;0&#39; cellpadding=&#39;0&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;div class=&#39;small_header&#39;&gt;<xsl:value-of select='$RES_PARAMETER_RESPONSE'/>&lt;/div&gt;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td align=&#39;left&#39;&gt;&#34;+
            &#34;&lt;div class=&#39;executionTime&#39;&gt;<xsl:value-of select='$RES_PARAMETER_EXECUTION_TIME'/>: &lt;strong&gt;&#34;+execTime+&#34;ms&lt;/strong&gt;&lt;/div&gt;&#34;+
	    &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td class=&#39;doubleborder&#39; align=&#39;left&#39;&gt;&lt;textarea class=&#39;textArea&#39; &gt;&#34;+response+&#34;&lt;/textarea&gt;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+	    
            &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;br /&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;100%&#39; bgcolor=&#39;#1D488D&#39; cellpadding=&#39;10&#39; cellspacing=&#39;0&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&lt;font class=&#39;white&#39;&gt;&amp;#xA9;<xsl:value-of select='$RES_PARAMETER_PARASOFT'/>&amp;#xA0;<xsl:value-of select='($toolName)'/>&amp;#xA0;<xsl:value-of select='($toolVer)'/>&amp;#xA0;<xsl:value-of select='$RES_PARAMETER_REPORTIMNG_SYSTEM'/>&amp;#xA0;&lt;/font&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/body&gt;&#34;+
            &#34;&lt;/html&gt;&#34;);
            doc.document.close();
    }
    </xsl:variable>
    
    <xsl:variable name="showDetailedMessage">
    function showDetails(time, id) {
        var doc = window.open(&#34;&#34;,&#34;_blank&#34;,&#34;&#34;);
        var details = document.getElementById(id).value;
        doc.document.write(
            &#34;&lt;!DOCTYPE html PUBLIC &#39;-//W3C//DTD XHTML 1.0 Transitional//EN&#39; &#39;http://www.w3.org/TR/xhtml1/DTD/xhtml1-transitional.dtd&#39;&gt;&#34;+
            &#34;&lt;html xmlns=&#39;http://www.w3.org/1999/xhtml&#39;&gt;&#34;+
            &#34;&lt;head&gt;&#34;+            
            &#34;&lt;title&gt;<xsl:value-of select='$RES_PARAMETER_DETAILED_ERROR_MESSAGE_LOWERCASE'/>&lt;/title&gt;&#34;+
            &#34;&lt;style type=&#39;text/css&#39;&gt;&#34;+
	    &#34;&lt;!--&#34;+
	    &#34;BODY,P,OL,TD,pre{font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;font-size: <xsl:value-of select="$base_font_size"/>;font-style: normal;color: #000000;}&#34;+
	    &#34;DIV.header{font-size: 32px; FONT-FAMILY: Arial, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;DIV.small_header{font-size: <xsl:value-of select="$small_header_font_size"/>; FONT-FAMILY: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif; COLOR: #427fb6 }&#34;+
	    &#34;FONT.time {font-size: <xsl:value-of select="$time_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #000000; padding-left:10px;}&#34;+
	    &#34;FONT.white {font-size: <xsl:value-of select="$base_font_size"/>;font-family: <xsl:value-of select="$base_font"/>, Helvetica, sans-serif;color: #FFFFFF;}&#34;+
	    &#34;TD.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;TABLE.header{background-color:#FFFFFF}&#34;+
	    &#34;TABLE.singleborder_blue{ border:2px solid #427fb6; height: 500px; padding-left:25px; padding-right:25px; padding-bottom:25px; padding-top:5px;}&#34;+
	    &#34;TABLE.singleborder{ border:1px solid #CBCBCB}&#34;+
	    &#34;TABLE.doubleborder{ border:2px solid #CBCBCB}&#34;+
            &#34;body {background-color: #E7F0F5;}&#34;+
            &#34;#detailedMessage {width:100%; height: 500px; resize: none; border-style: none; border-color: Transparent; outline: none; padding:0px; overflow:auto;}&#34;+
            &#34;.messageHeader {width:100%; background-color:#ccdddd; border: solid 1px #99aaaa; text-align:center;}&#34;+
            &#34;--&gt;&#34;+
            &#34;&lt;/style&gt;&lt;/head&gt;&#34;+
	    &#34;&lt;body&gt;&#34;+
			generateHeader() +
            &#34;&lt;table width=&#39;100%&#39; cellspacing=&#39;0&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td style=&#39;padding:5px&#39; align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;font class=&#39;time&#39;&gt;&#34;+time+&#34;&lt;/font&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;95%&#39; class=&#39;singleborder_blue&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bgcolor=&#39;#FFFFFF&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&lt;td align=&#39;center&#39; valign=&#39;top&#39;&gt;&#34;+
            &#34;&lt;table border=&#39;0&#39; cellpadding=&#39;0&#39; cellspacing=&#39;0&#39; bordercolor=&#39;#99aaaa&#39;&gt;&#34;+

	    &#34;&lt;tr&gt;&#34;+
	    &#34;&lt;td&gt;&lt;div class=&#39;header&#39; align=&#39;center&#39;&gt;<xsl:value-of select='$RES_PARAMETER_DETAILED_ERROR_MESSAGE'/>&lt;/div&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;br /&gt;&#34;+
	    &#34;&lt;table class=&#39;doubleborder&#39; width=&#39;100%&#39; cellspacing=&#39;0&#39; cellpadding=&#39;0&#39;&gt;&#34;+
            &#34;&lt;tr&gt;&#34;+            
			&#34;&lt;td align=&#39;left&#39;&gt;&lt;textarea name=&#39;detailedMessage&#39; id=&#39;detailedMessage&#39;&gt;&#34;+details+&#34;&lt;/textarea&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/td&gt;&#34;+
	    &#34;&lt;/tr&gt;&#34;+
	    &#34;&lt;/table&gt;&#34;+
	    &#34;&lt;br /&gt;&#34;+
            &#34;&lt;table align=&#39;center&#39; width=&#39;100%&#39; bgcolor=&#39;#1D488D&#39; cellpadding=&#39;10&#39; cellspacing=&#39;0&#39;&gt;&#34;+
	    &#34;&lt;tr&gt;&#34;+
            &#34;&lt;td align=&#39;center&#39;&gt;&lt;font class=&#39;white&#39;&gt;&amp;#xA9;<xsl:value-of select='$RES_PARAMETER_PARASOFT'/>&amp;#xA0;<xsl:value-of select='($toolName)'/>&amp;#xA0;<xsl:value-of select='($toolVer)'/>&amp;#xA0;<xsl:value-of select='$RES_PARAMETER_REPORTIMNG_SYSTEM'/>&amp;#xA0;&lt;/font&gt;&lt;/td&gt;&#34;+
            &#34;&lt;/tr&gt;&#34;+
            &#34;&lt;/table&gt;&#34;+
            &#34;&lt;/body&gt;&#34;+
            &#34;&lt;/html&gt;&#34;);
            doc.document.close();
    }
    </xsl:variable>

    <xsl:variable name="time" select="/ResultsSession/@time"/>
    <xsl:variable name="toolName" select="/ResultsSession/@toolName"/>
    <xsl:variable name="toolVer" select="/ResultsSession/@toolVer"/>
    <xsl:variable name="os_name" select="/ResultsSession/@os_name"/>    
    <xsl:variable name="org_time" select="/ResultsSession/@time" saxon:assignable="yes"/>
    <xsl:variable name="testing_process_problems" select="count(/ResultsSession/*/TestingProcessProblems)"/>
    <xsl:variable name="codereview" select="count(/ResultsSession/CodeReview)"/>

    <xsl:variable name="goals" select="count(/ResultsSession/Goals/Goal[@active = 'true'])"/>
    <xsl:variable name="show_recommended" select="count(/ResultsSession/*/Goal)"/>
    
    <xsl:variable name="statistics" select="count(/ResultsSession/Statistics/History/Graph)"/>
    
    <xsl:variable name="cr_graph_id">cr</xsl:variable>
    <xsl:variable name="cr_history" select="count(/ResultsSession/CodeReview/History/Graph[@id=$cr_graph_id])"/>
    
    <xsl:variable name="metrics" select="count(/ResultsSession/Metrics)"/>
    <xsl:variable name="metrics_nmb" select="count(/ResultsSession/Metrics/Metric)"/>
    <xsl:variable name="metrics_inv_symbols" select="/ResultsSession/Metrics/@invSymbols"/>
    <xsl:variable name="max_visible_depth" select="/ResultsSession/Metrics/@visibleDepth"/> 
    
    <xsl:variable name="coding_standards" select="count(/ResultsSession/CodingStandards)"/>
    <xsl:variable name="cs_projects_nmb" select="count(/ResultsSession/CodingStandards/Projects/Project)"/>
    <xsl:variable name="cs_errors_nmb" select="count(/ResultsSession/CodingStandards/StdViols/*[not(@supp='true')])"/>
    <xsl:variable name="cs_supp_errors_nmb" select="count(/ResultsSession/CodingStandards/StdViols/*[@supp='true'])"/>
    <xsl:variable name="cs_rules" select="count(/ResultsSession/CodingStandards/Rules)"/>

    <xsl:variable name="checkedlines_graph_id">lns</xsl:variable>
    <xsl:variable name="cs_history" select="count(/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id])"/>
    
    <xsl:variable name="functional" select="count(/ResultsSession/FunctionalTests)"/>
    <xsl:variable name="func_errors_nmb" select="count(/ResultsSession/FunctionalTests/FuncViols/*[not(@supp='true')])"/>

    <xsl:variable name="change_advisor" select="count(/ResultsSession/ChangeAdvisor)"/>
    <xsl:variable name="change_impacts_nmb" select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[not(@supp='true')])"/>

    <xsl:variable name="func_tasks_graph_id">tsks</xsl:variable> 
    <xsl:variable name="func_testcases_graph_id">tc</xsl:variable>
     
    <xsl:variable name="func_tc_history" select="count(/ResultsSession/FunctionalTests/History/Graph[@id=$func_testcases_graph_id])"/>
    <xsl:variable name="func_history" select="count(/ResultsSession/FunctionalTests/History/Graph[@id=$func_tasks_graph_id])"/>

    <xsl:variable name="generation" select="count(/ResultsSession/Generation)"/>
    <xsl:variable name="tg_projects_info_nmb" select="count(/ResultsSession/Generation/Projects/GenerationProjectInfo)"/>
    <xsl:variable name="tg_info_nmb" select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo)"/>
    
    <xsl:variable name="execution" select="count(/ResultsSession/Exec)"/>
    <xsl:variable name="exec_errors_nmb" select="count(/ResultsSession/Exec/ExecViols/*[not(@supp='true')])"/>
    <xsl:variable name="exec_supp_errors_nmb" select="count(/ResultsSession/Exec/ExecViols/*[@supp='true'])"/>

    <xsl:variable name="subCategoryId_LeakSummary">13</xsl:variable> 
    
    <xsl:variable name="exec_tasks_graph_id">tsks</xsl:variable> 
    <xsl:variable name="exec_testcases_graph_id">tc</xsl:variable>
     
    <xsl:variable name="exec_tc_history" select="count(/ResultsSession/Exec/History/Graph[@id=$exec_testcases_graph_id])"/>
    <xsl:variable name="exec_history" select="count(/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id])"/>
    
    <xsl:variable name="exec_proj" select="count(/ResultsSession/Exec/Projects/*)"/>
    
    <xsl:variable name="exec_cvg" select="count(/ResultsSession/Exec/Coverage)"/>    
    <xsl:variable name="exec_cvg_types" select="count(/ResultsSession/Exec/Coverage/Types/CvgType)"/>

    <xsl:variable name="exec_cvg_graph_id">cvg</xsl:variable>
    <xsl:variable name="exec_cvg_history" select="count(/ResultsSession/Exec/Coverage/History/Graph[@id=$exec_cvg_graph_id])"/>
    
    <xsl:variable name="cs_goal_mode" select="/ResultsSession/CodingStandards/Goal/@mode"/>
    <xsl:variable name="cs_goal_date" select="/ResultsSession/CodingStandards/Goal/@date"/>
    <xsl:variable name="cs_goal_happy" select="/ResultsSession/CodingStandards/Goal/@happy"/>
    <xsl:variable name="cs_goal_happy_only" select="/ResultsSession/CodingStandards/Goal/@onlyHappy"/>

    <xsl:variable name="goals_graph_id">gls</xsl:variable> 
    <xsl:variable name="goals_history" select="count(/ResultsSession/Goals/History/Graph[@id=$goals_graph_id])"/>

    <xsl:variable name="memory_session_statistics">memory_session_statistics</xsl:variable> 
    <xsl:variable name="time_session_statistics">time_session_statistics</xsl:variable>
    <xsl:variable name="memory_stats_history" select="count(/ResultsSession/Statistics/History/Graph[@id=$memory_session_statistics])"/>
    <xsl:variable name="time_stats_history" select="count(/ResultsSession/Statistics/History/Graph[@id=$time_session_statistics])"/>

    <xsl:variable name="static_details" select="count(/ResultsSession/CodingStandards/TestedFilesDetails/*)"/>    
    <xsl:variable name="cr_details" select="count(/ResultsSession/CodeReview/CodeReviewDetails/*)"/>
    <xsl:variable name="exec_details" select="count(/ResultsSession/ExecutedTestsDetails/*)"/>    

    <xsl:variable name="first_back_to_top" saxon:assignable="yes">true</xsl:variable>

   <!-- =========== extracts total value for author from list of authors values =================== -->
   
    <saxon:function name="results:getTotalValue">
       <xsl:param name="values"/>
       <xsl:param name="authidx"/>   
    
       <xsl:variable name="currauthidx" saxon:assignable="yes">1</xsl:variable>
       <xsl:variable name="value" saxon:assignable="yes" select="$values"/>
       <saxon:while test="$currauthidx &lt; $authidx">
          <saxon:assign name="currauthidx" select="$currauthidx+1"/>
          <saxon:assign name="value" select="substring-after($value,';')"/>                           
       </saxon:while>
       <saxon:return select="substring-before($value,';')"/>    
                    
    </saxon:function>

    <!-- =========== calculates sum for items on the same positions from given lists e.g. for '0,0,2' and '2,3,3' the result is '2,3,5' ============ -->

    <saxon:function name="results:makeSUM">
    
        <xsl:param name="input1"/>
        <xsl:param name="input2"/>
        <xsl:param name="separator"/>

        <xsl:variable name="returnValue" saxon:assignable="yes"></xsl:variable>

        <xsl:if test="string-length($input1) = 0">
            <saxon:assign name="returnValue" select="$input2"/> 
        </xsl:if>
        <xsl:if test="string-length($input2) = 0">
            <saxon:assign name="returnValue" select="$input1"/> 
        </xsl:if>       

        <xsl:if test="string-length($returnValue) = 0">

            <xsl:variable name="valueItr1" saxon:assignable="yes" select="$input1"/>
            <xsl:variable name="valueItr2" saxon:assignable="yes" select="$input2"/>

            <xsl:variable name="value1" saxon:assignable="yes"/>
            <xsl:variable name="value2" saxon:assignable="yes"/>
       
            <saxon:while test="string-length($valueItr1) > 0 and string-length($valueItr2) > 0">
       
                <saxon:assign name="value1" select="substring-before($valueItr1,$separator)"/>                           
                <saxon:assign name="value2" select="substring-before($valueItr2,$separator)"/>
                                     
                <saxon:assign name="valueItr1" select="substring-after($valueItr1,$separator)"/>                           
                <saxon:assign name="valueItr2" select="substring-after($valueItr2,$separator)"/>
                                     
                <saxon:assign name="returnValue" select="concat($returnValue,$value1 + $value2,$separator)"/>                           
            </saxon:while>
        </xsl:if>       
       
        <saxon:return select="$returnValue"/>    
                    
    </saxon:function>

   
    <!-- =========== compares authors according to ignore case settings  ============ -->
    
    <saxon:function name="authors:compare">
        <xsl:param name="author1"/>
        <xsl:param name="author2"/>   
        
        <xsl:if test="$authors_ignorecase = 'true'">             
            <saxon:return select="textutil:uppercase($author1)= textutil:uppercase($author2)"/>
        </xsl:if>
        <xsl:if test="$authors_ignorecase != 'true'">                                  
            <saxon:return select="$author1 = $author2"/>            
        </xsl:if>                        
    </saxon:function>
    
    <!-- =================  print goals ============================ -->

    <xsl:template name="print_goals">
       <xsl:param name="violationsList"/>

       <xsl:variable name="prevGoals" saxon:assignable="yes"></xsl:variable>
       <xsl:variable name="goalsResult" saxon:assignable="yes"></xsl:variable>
       <xsl:variable name="separator">,</xsl:variable>
    
       <xsl:for-each select="$violationsList">
           <xsl:sort select="@goals"/>
           
           <xsl:variable name="currGoals" select="@goals"/>
           <xsl:if test="$currGoals != $prevGoals">             
              <saxon:assign name="prevGoals" select="$currGoals"/>
              <saxon:assign name="goalsResult" select="results:makeSUM($goalsResult,$currGoals,$separator)"/>
          </xsl:if>           
       </xsl:for-each> 
     
       <xsl:call-template name="print_active_goals">
          <xsl:with-param name="activeGoals" select="$goalsResult"/>
          <xsl:with-param name="separator" select="$separator"/>
       </xsl:call-template>
    
    </xsl:template>
    
    <!-- =================  print active goals ============================ -->
    
    <xsl:template name="print_active_goals">    
       <xsl:param name="activeGoals"/>
       <xsl:param name="separator"/>
    
       <xsl:variable name="idx" saxon:assignable="yes">1</xsl:variable>
       <xsl:variable name="dispIdx" saxon:assignable="yes">1</xsl:variable>

       <xsl:variable name="activeGoalsItr" saxon:assignable="yes" select="$activeGoals"/>
       <xsl:variable name="value" saxon:assignable="yes"/>

       <saxon:while test="string-length($activeGoalsItr) > 0">
       
          <saxon:assign name="value" select="substring-before($activeGoalsItr,$separator)"/>
          <saxon:assign name="activeGoalsItr" select="substring-after($activeGoalsItr,$separator)"/>
          
          <xsl:if test="$value > 0 and /ResultsSession/Goals/Goal[$idx]/@active = 'true'">
            <xsl:if test="$dispIdx > 1">
               ,<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
            <xsl:value-of select="/ResultsSession/Goals/Goal[$idx]/@name"/>                        
            <saxon:assign name="dispIdx" select="$dispIdx + 1"/>
          </xsl:if>
          <saxon:assign name="idx" select="$idx + 1"/>
                                     
       </saxon:while>
           
    </xsl:template>

    <!-- =================  make indentation using spaces ============================ -->
    
    <xsl:template name="make_indentation">    
       <xsl:param name="indentation"/>
    
       <xsl:variable name="idx" saxon:assignable="yes">0</xsl:variable>
       
       <saxon:while test="$indentation > $idx">
          <saxon:assign name="idx" select="$idx+1"/>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>                        
       </saxon:while>
           
   	</xsl:template>

    <!-- =================  format time ============================ -->

    <xsl:template name="format_time">
       <saxon:assign name="org_time" select="translate($org_time,' ','_')"/>
       <saxon:assign name="org_time" select="translate($org_time,'/','-')"/>
       <saxon:assign name="org_time" select="translate($org_time,':','-')"/>
    </xsl:template>

    <!-- =============== img_ref ============== -->

    <xsl:template name="img_ref">
    <xsl:param name="src"/>
    <xsl:param name="alt"/>

    <xsl:call-template name="image_ref">
    <xsl:with-param name="src" select="($src)"/>
    <xsl:with-param name="alt" select="($alt)"/>
    <xsl:with-param name="ext" select="'.jpeg'"/>
    </xsl:call-template>

    </xsl:template>

    <!-- =============== image_ref ============== -->
    
    <xsl:template name="image_ref">
    <xsl:param name="src"/>
    <xsl:param name="alt"/>
    <xsl:param name="ext"/>
    
    <xsl:if test="(($report_type) = ($disk_report)) or ($report_format_mode='pdf')">
    <img src="{$src}" alt="{$alt}"/>    
    </xsl:if>    
    <xsl:if test="(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
       <xsl:if test="not($attachments = 'true')">
       <xsl:variable name="src_name" select="substring-before($src,'.')"/>
       <img src="cid:{$src_name}" alt="{$src_name}"></img>
       </xsl:if>
       <xsl:if test="$attachments = 'true'">
       <img src="{$src}" alt="{$alt}"/>    
       </xsl:if>
    </xsl:if>    
    <xsl:if test="($report_type) = ($tcm_report)">
    <xsl:variable name="jsp_src" select="concat('/results/img_ref.jsp?id=',$src)"/>
    <img src="{$jsp_src}" alt="{$alt}"></img>
    </xsl:if>
    </xsl:template>

    <!-- =============== encoded_image_ref ============== -->
    
    <xsl:template name="encoded_image_ref">
       <xsl:param name="src"/>
       <xsl:param name="alt"/>
    
       <xsl:if test="(($report_type) = ($disk_report)) or ($report_format_mode='pdf')">
       &#34;&lt;img src=&#39;<xsl:value-of select="($src)"/>&#39; alt=&#39;<xsl:value-of select="($alt)"/>&#39;/>&#34;    
       </xsl:if>    
       <xsl:if test="($report_type) = ($tcm_report)">
       <xsl:variable name="jsp_src" select="concat('/results/img_ref.jsp?id=',$src)"/>
        &#34;&lt;img src=&#39;<xsl:value-of select="($jsp_src)"/>&#39; alt=&#39;<xsl:value-of select="($alt)"/>&#39;/>&#34;
       </xsl:if>
    </xsl:template>
    
    <!-- =============== encoded_background ============== -->
    
    <xsl:template name="encoded_background">
       <xsl:param name="src"/>
    
       <xsl:if test="(($report_type) = ($disk_report)) or ($report_format_mode='pdf')">
       &#34;background=&#39;<xsl:value-of select="($src)"/>&#39;&#34;    
       </xsl:if>    
       <xsl:if test="($report_type) = ($tcm_report)">
       <xsl:variable name="jsp_src" select="concat('/results/img_ref.jsp?id=',$src)"/>
       &#34;background=&#39;<xsl:value-of select="($jsp_src)"/>&#39;&#34;    
       </xsl:if>
    </xsl:template>

    <!-- =============== img_background ============== -->
    
    <xsl:template name="img_background">
    <xsl:param name="bkg"/>
    <xsl:param name="src"/>
    <xsl:param name="alt"/>
    <xsl:param name="align"/>
    <xsl:param name="width"/>
    
    <xsl:if test="(($report_type) = ($disk_report)) or ($report_format_mode='pdf')">    
    <td bgcolor="{$headerblue_color}" background="{$bkg}" height="80px" width="{$width}" align="{$align}">
    <xsl:if test="$src">
	    <xsl:call-template name="image_ref">
	    <xsl:with-param name="src" select="($src)"/>   
	    <xsl:with-param name="alt" select="($alt)"/>
	    <xsl:with-param name="ext" select="'.jpg'"/>
	    </xsl:call-template>
 	</xsl:if>    
    </td>
    </xsl:if>    
    <xsl:if test="(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
       <xsl:if test="not($attachments = 'true')">
   		<xsl:variable name="src_name" select="substring-before($bkg,'.jpg')"/>
     		<td bgcolor="{$headerblue_color}" background="cid:{$src_name}" width="{$width}" align="{$align}">
		<xsl:if test="$src">
	       <xsl:call-template name="image_ref">
	       <xsl:with-param name="src" select="($src)"/>   
	       <xsl:with-param name="alt" select="($alt)"/>
	       <xsl:with-param name="ext" select="'.jpg'"/>
	       </xsl:call-template>    
       </xsl:if>
       </td>
       </xsl:if>
       <xsl:if test="$attachments = 'true'">
       <td bgcolor="{$headerblue_color}" background="{$bkg}" width="{$width}" align="{$align}">
       <xsl:if test="$src">
	       <xsl:call-template name="image_ref">
	       <xsl:with-param name="src" select="($src)"/>   
	       <xsl:with-param name="alt" select="($alt)"/>
	       <xsl:with-param name="ext" select="'.jpg'"/>   
	       </xsl:call-template>
       </xsl:if>    
       </td>
       </xsl:if>
    </xsl:if>    
    <xsl:if test="(($report_type) = ($tcm_report)) and not($report_format_mode='pdf')">
    <xsl:variable name="jsp_src" select="concat('/results/img_ref.jsp?id=',$bkg)"/>
    <td bgcolor="{$headerblue_color}" background="{$jsp_src}" width="{$width}" align="{$align}">
    <xsl:if test="$src">
	    <xsl:call-template name="image_ref">
	    <xsl:with-param name="src" select="($src)"/>   
	    <xsl:with-param name="alt" select="($alt)"/>
	    <xsl:with-param name="ext" select="'.jpg'"/>
	    </xsl:call-template>
    </xsl:if>    
    </td>
    </xsl:if>
    </xsl:template>
    
    <!-- =============== standard_link_ref ============== -->
    
    <xsl:template name="standard_link_ref">
    <xsl:param name="href"/>
    <xsl:param name="label"/>
    <xsl:param name="class"/>
    <xsl:param name="id"/>
    <xsl:param name="email_class"/>
    <xsl:if test="(($report_type) = ($disk_report)) or (($report_type) = ($tcm_report)) or ($report_format_mode='pdf')">
    <xsl:if test="not(string-length($id) > 0)">
    <a  class="{$class}" href="{$href}">
    <xsl:value-of select="($label)"/>   
    </a>
    </xsl:if>
    <xsl:if test="(string-length($id) > 0)">
    <a id="{$id}" class="{$class}" href="{$href}">
    <xsl:value-of select="($label)"/>   
    </a>
    </xsl:if>
    </xsl:if>        
    <xsl:if test="(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
    <xsl:if test="not(string-length($email_class) > 0)">
    <xsl:variable name="class_id" select="substring-before($class,'_link')"/>   
    <font class="{$class_id}">
    <xsl:value-of select="($label)"/>   
    </font> 
    </xsl:if>
    <xsl:if test="string-length($email_class) > 0">
    <font class="{$email_class}">
    <xsl:value-of select="($label)"/>   
    </font>
    </xsl:if>
    </xsl:if>
    </xsl:template>
    
    <!-- =================  format_author_total_delta ============================ -->
    
    <xsl:template name="format_author_total_delta">
       <xsl:param name="delta"/>
    
       <xsl:variable name="totalValue" saxon:assignable="yes">0</xsl:variable>
       <xsl:variable name="currValue" saxon:assignable="yes">0</xsl:variable>
       <xsl:variable name="restDeltas" saxon:assignable="yes" select="$delta"/>
       
       <saxon:while test="string-length($restDeltas) > 0">
          <saxon:assign name="currValue" select="substring-before($restDeltas,',')"/>                           
          <saxon:assign name="totalValue" select="$currValue + $totalValue"/>                           
          <saxon:assign name="restDeltas" select="substring-after($restDeltas,',')"/>                           
       </saxon:while>

       <xsl:call-template name="format_total_delta">
          <xsl:with-param name="delta" select="($totalValue)"/>
       </xsl:call-template>
    </xsl:template>         

    <xsl:template name="format_delta_position">
       <xsl:param name="delta"/>
       <xsl:param name="position"/>
    
       <xsl:variable name="idx" saxon:assignable="yes">0</xsl:variable>
       <xsl:variable name="restDeltas" saxon:assignable="yes" select="$delta"/>
       
       <saxon:while test="string-length($restDeltas) > 0 and $position > $idx">
          <saxon:assign name="idx" select="$idx + 1"/>                           
          <saxon:assign name="restDeltas" select="substring-after($restDeltas,',')"/>                           
       </saxon:while>

       <xsl:call-template name="format_total_delta">
          <xsl:with-param name="delta" select="substring-before($restDeltas,',')"/>
       </xsl:call-template>
    </xsl:template>         
    
    <xsl:template name="format_total_delta">
       <xsl:param name="delta"/>
        
       <xsl:variable name="fdelta" saxon:assignable="yes" select="($delta)"/>
       <xsl:if test="not($delta='0') and not(string-length(substring-after($delta,'-')) > 0)">
          <saxon:assign name="fdelta" select="concat('+',$fdelta)"/>
       </xsl:if>
       <xsl:value-of select="($fdelta)"/>  
    </xsl:template>

    <!-- =============== generate header ============== -->

    <xsl:template name="header_image">
    <xsl:variable name="img_uri1" select="concat(($output_dir),($header_exp_img))"/>
    <xsl:variable name="img_url1" select="translate($img_uri1, '\','/')"/>
    <xsl:variable name="img_uri2" select="concat(($output_dir),($header_img))"/>
    <xsl:variable name="img_url2" select="translate($img_uri2, '\','/')"/>
    <xsl:variable name="img_uri3" select="concat(($output_dir),($header_logo_img))"/>
    <xsl:variable name="img_url3" select="translate($img_uri3, '\','/')"/>
    <xsl:variable name="res_img" saxon:assignable="yes"></xsl:variable>
    <saxon:assign name="res_img" 
        select="graph:publish($img_url1,$header_exp_img)"/>
    <saxon:assign name="res_img" 
        select="graph:publish($img_url2,$header_img)"/>
    <saxon:assign name="res_img" 
        select="graph:publish($img_url3,$header_logo_img)"/>
        
    <table width="100%" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">30% 40% 30%</xsl:attribute>
        </xsl:if>
        <tr>
        
    <xsl:call-template name="img_background">
    <xsl:with-param name="bkg" select="($header_exp_img)"/>
    <xsl:with-param name="src" select="($header_logo_img)"/>   
    <xsl:with-param name="alt" select="($header_logo_img)"/>
    <xsl:with-param name="align">left</xsl:with-param>
    <xsl:with-param name="width">30%</xsl:with-param>
    </xsl:call-template>
    
    <xsl:call-template name="img_background">
    <xsl:with-param name="bkg" select="($header_exp_img)"/>
    <xsl:with-param name="src" select="($header_img)"/>   
    <xsl:with-param name="alt" select="($header_img)"/>
    <xsl:with-param name="align">center</xsl:with-param>
    <xsl:with-param name="width">40%</xsl:with-param>
    </xsl:call-template>
    
    <xsl:call-template name="img_background">
    <xsl:with-param name="bkg" select="($header_exp_img)"/>    
    <xsl:with-param name="align">center</xsl:with-param>
    <xsl:with-param name="width">30%</xsl:with-param>
    </xsl:call-template>
    </tr></table>
    </xsl:template>
    
    <!-- =================  authors_header ============================ -->
    <xsl:template name="authors_header">
    
    <table width='{$width}' border='0' cellpadding='0' cellspacing='0'>
    	<xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">20% 60% 20%</xsl:attribute>
        </xsl:if>
    <tr>
    <td width="20%"></td>
    <td width="60%" align="center"><div class="small_header"><xsl:value-of select="$RES_TASKS_BY_AUTHOR"/></div></td>
    <td width="20%" align="right">
       <xsl:if test="not($report_type = $email_report)">
         <xsl:call-template name="back_to_top"/>
       </xsl:if>
    </td>
    </tr>
    </table>    
        
    </xsl:template>
    
    <!-- =============== generate back to top  ============== -->
    
    <xsl:template name="back_to_top">
    	<xsl:if test="not($report_format_mode='pdf')">
    		<a class="blue_link" href="#top"><xsl:value-of select="$RES_BACK_TO_TOP"/></a>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />
    	</xsl:if>
	</xsl:template>
	
	<!-- =============== generate analysis top link  ============== -->
	
	<xsl:template name="display_linked_menu_item">
	<xsl:param name="text" />
	<xsl:param name="link"/>
    <td align="left" nowrap="true">
        <a class="blue_link" href="{$link}"><b><xsl:value-of select="$text"/> &gt;</b></a> 
    </td>  
    </xsl:template>
	
	<!-- =================  pre-table header for author tables ============================ -->

	<xsl:template name="details_table_auth_header">
		<xsl:param name="auth" />
		<xsl:param name="number" />
		<xsl:param name="message" />
		<xsl:param name="colspan">2</xsl:param>
		<xsl:param name="anchor" />

		<td style="padding-left:20px;" colspan="{$colspan}" align="left" nowrap="nowrap">
			<xsl:if test="$anchor">
				<a name="{$anchor}"></a>
			</xsl:if>
			<b>
				<xsl:value-of select="($auth)" />
			</b>
			<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />
			<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />			
			<xsl:value-of select="$message" />			
			:
			<xsl:value-of select="($nbsp)" disable-output-escaping="yes" />
			<xsl:value-of select="($number)" />
		</td>
		<td align="right">
            <xsl:if test="not($report_type = $email_report) and ($number &gt; 0)">
                 <xsl:call-template name="back_to_top"/>
            </xsl:if>
		</td>

	</xsl:template>
	
    <!-- =============== generate footer ============== -->

    <xsl:template name="footer_image">
    <xsl:variable name="img_uri1" select="concat(($output_dir),($footer_exp_img))"/>
    <xsl:variable name="img_url1" select="translate($img_uri1, '\','/')"/>
    <xsl:variable name="img_uri2" select="concat(($output_dir),($footer_img))"/>
    <xsl:variable name="img_url2" select="translate($img_uri2, '\','/')"/>
    <xsl:variable name="res_img" saxon:assignable="yes"></xsl:variable>
    <saxon:assign name="res_img" 
        select="graph:publish($img_url1,$footer_exp_img)"/>
    <saxon:assign name="res_img" 
        select="graph:publish($img_url2,$footer_img)"/>
    <tr><td><br/><table width="{$width}" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
        <tr>
    <xsl:call-template name="img_background">
    <xsl:with-param name="bkg" select="($footer_exp_img)"/>
    <xsl:with-param name="src" select="($footer_img)"/>   
    <xsl:with-param name="alt" select="($footer_img)"/>
    <xsl:with-param name="align">left</xsl:with-param>
    <xsl:with-param name="width">100%</xsl:with-param>
    </xsl:call-template>
    </tr></table></td></tr>
    </xsl:template>
    
    <!-- =============== generate graph ============== -->
        
    <xsl:template name="generate_graph">
        <xsl:param name="graph"/>
        <xsl:param name="img_name"/>
        <xsl:param name="auth"/>

        <xsl:variable name="x_data" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="y_data" saxon:assignable="yes"></xsl:variable>
        
        <xsl:variable name="title" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="x_title" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="y_title" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="y2_title" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="item_desc" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="item_colors" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="sec_ser" saxon:assignable="yes"></xsl:variable>

        <xsl:if test="string-length($auth) > 0">
           <saxon:assign name="x_data" select="$graph/Authors/Author[@name = $auth]/X"/>
           <saxon:assign name="y_data" select="$graph/Authors/Author[@name = $auth]/Y"/>

           <saxon:assign name="title" select="$graph/Authors/@title"/>
           <saxon:assign name="x_title" select="$graph/Authors/@xTitle"/>
           <saxon:assign name="y_title" select="$graph/Authors/@yTitle"/>
           <saxon:assign name="y2_title" select="$graph/Authors/@yTitle2"/>
           <saxon:assign name="sec_ser" select="$graph/Authors/@secSer"/>
        
           <xsl:for-each select="$graph/Categories/Category[string-length(@authPos) > 0]">
              <xsl:sort select="@authPos"/>
              
              <xsl:if test="string-length($item_desc) > 0"><saxon:assign name="item_desc"><xsl:value-of select="concat($item_desc,',')"/></saxon:assign></xsl:if>              
              <saxon:assign name="item_desc" select="concat($item_desc,@name)"/>
              <xsl:if test="string-length($item_colors) > 0"><saxon:assign name="item_colors"><xsl:value-of select="concat($item_colors,',')"/></saxon:assign></xsl:if>              
              <saxon:assign name="item_colors" select="concat($item_colors,@color)"/>
           </xsl:for-each>
           
        </xsl:if>
        <xsl:if test="not(string-length($auth) > 0)">
           <saxon:assign name="x_data" select="$graph/Total/X"/>
           <saxon:assign name="y_data" select="$graph/Total/Y"/>

           <saxon:assign name="title" select="$graph/Total/@title"/>
           <saxon:assign name="x_title" select="$graph/Total/@xTitle"/>
           <saxon:assign name="y_title" select="$graph/Total/@yTitle"/>
           <saxon:assign name="y2_title" select="$graph/Total/@yTitle2"/>
           <saxon:assign name="sec_ser" select="$graph/Total/@secSer"/>
        
           <xsl:for-each select="$graph/Categories/Category[string-length(@pos) > 0]">
              <xsl:sort select="@pos"/>
              
              <xsl:if test="string-length($item_desc) > 0"><saxon:assign name="item_desc"><xsl:value-of select="concat($item_desc,',')"/></saxon:assign></xsl:if>              
              <saxon:assign name="item_desc" select="concat($item_desc,@name)"/>
              <xsl:if test="string-length($item_colors) > 0"><saxon:assign name="item_colors"><xsl:value-of select="concat($item_colors,',')"/></saxon:assign></xsl:if>              
              <saxon:assign name="item_colors" select="concat($item_colors,@color)"/>
           </xsl:for-each>
           
        </xsl:if>

        <xsl:if test="string-length($sec_ser) > 0">
        
           <xsl:call-template name="graph">
              <xsl:with-param name="chart_type">daxis</xsl:with-param>
              <xsl:with-param name="y_data" select="$y_data"/>
              <xsl:with-param name="x_data" select="$x_data"/>
              <xsl:with-param name="item_desc" select="$item_desc"/>
              <xsl:with-param name="item_colors" select="$item_colors"/>
              <xsl:with-param name="title" select="$title"/>
              <xsl:with-param name="x_title" select="$x_title"/>
              <xsl:with-param name="y_title" select="$y_title"/>
              <xsl:with-param name="img_name" select="$img_name"/>
              <xsl:with-param name="y2_title" select="$y2_title"/>
              <xsl:with-param name="sec_ser" select="$sec_ser"/>
           </xsl:call-template>
        </xsl:if>
        <xsl:if test="not(string-length($sec_ser) > 0)">
        
           <xsl:call-template name="graph">
              <xsl:with-param name="chart_type">line</xsl:with-param>
              <xsl:with-param name="y_data" select="$y_data"/>
              <xsl:with-param name="x_data" select="$x_data"/>
              <xsl:with-param name="item_desc" select="$item_desc"/>
              <xsl:with-param name="item_colors" select="$item_colors"/>
              <xsl:with-param name="title" select="$title"/>
              <xsl:with-param name="x_title" select="$x_title"/>
              <xsl:with-param name="y_title" select="$y_title"/>
              <xsl:with-param name="img_name" select="$img_name"/>
           </xsl:call-template>
        </xsl:if>
    </xsl:template>

    <!-- =============== generate graph ============== -->
    
    <xsl:template name="graph">
    <xsl:param name="chart_type"/>  
    <xsl:param name="y_data"/>
    <xsl:param name="x_data"/>
    <xsl:param name="item_desc"/>
    <xsl:param name="item_colors"/>
    <xsl:param name="title"/>
    <xsl:param name="x_title"/> 
    <xsl:param name="y_title"/>
    <xsl:param name="img_name"/>
    <xsl:param name="y2_title"/>
    <xsl:param name="sec_ser"/>
    <xsl:param name="sec_start"/>
    
    <xsl:variable name="img_uri" select="concat(($output_dir),($img_name),'.jpeg')"/>
    <xsl:variable name="img_url" select="translate($img_uri, '\','/')"/>
    <xsl:variable name="img_file" select="concat(($img_name),'.jpeg')"/>
  
    <xsl:variable name="res_graph" saxon:assignable="yes"></xsl:variable>
    <!-- standard axis -->
    <xsl:if test="not(string-length($sec_ser) > 0)">
    <saxon:assign name="res_graph" 
         select="graph:generate($img_url,$chart_type,$y_data,$x_data,$item_desc,$title,$x_title,$y_title,620,220,$item_colors)"/>
    </xsl:if>   
   <!-- dual axis -->
    <xsl:if test="string-length($sec_ser) > 0 and not(string-length($sec_start) > 0)">
    <saxon:assign name="res_graph" 
         select="graph:generate($img_url,$chart_type,$y_data,$x_data,$item_desc,$title,$x_title,$y_title,$item_colors,$y2_title,$sec_ser,620,280)"/>
    </xsl:if>   
    <xsl:if test="string-length($sec_ser) > 0 and (string-length($sec_start) > 0)">
    <saxon:assign name="res_graph" 
         select="graph:generate($img_url,$chart_type,$y_data,$x_data,$item_desc,$title,$x_title,$y_title,$item_colors,$y2_title,$sec_ser,$sec_start,620,280)"/>
    </xsl:if>   

    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='2' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td align="center">
    <xsl:call-template name="img_ref">
    <xsl:with-param name="src" select="($img_file)"/>   
    <xsl:with-param name="alt" select="($img_file)"/>   
    </xsl:call-template>    
    </td>
    </tr>   
    </table>
    </xsl:template>   
    
    <!-- ================= print text with associations information  ============================ -->
    <xsl:template name="associations">
        <xsl:if test="(($associations = 'true') and (count(./assoc) > 0))">
            <xsl:variable name="assocs" select="./assoc"/>
            <xsl:variable name="tags" select="/ResultsSession/AssocUrls/Tag"/>			        
            <xsl:for-each select="$tags">
                <xsl:variable name="currTag" select="@name"/>
                <xsl:variable name="assocsNumber" select="count($assocs[@tag=$currTag])" saxon:assignable="yes"/>			            
                <xsl:if test="($assocsNumber) > 0">
                    <b><xsl:value-of select="/ResultsSession/AssocUrls/Tag[@name=$currTag]/@disp"/></b> :
                    <xsl:for-each select="$assocs[@tag=$currTag]">
                        <xsl:if test="string-length(@templ) > 0">
                            <xsl:variable name="templateId" select="@templ"/>
                            <xsl:variable name="url" select="/ResultsSession/AssocUrls/Url[@id=$templateId]/@url" saxon:assignable="yes"/>
                            <xsl:if test="contains($url, '[%ID%]')">
                                <saxon:assign name="url"><xsl:value-of select="substring-before($url,'[%ID%]')"/><xsl:value-of select="@id"/><xsl:value-of select="substring-after($url,'[%ID%]')"/></saxon:assign>
                            </xsl:if>
                            <xsl:if test="contains($url, '${id}')">
                                <saxon:assign name="url"><xsl:value-of select="substring-before($url,'${id}')"/><xsl:value-of select="@id"/><xsl:value-of select="substring-after($url,'${id}')"/></saxon:assign>
                            </xsl:if>
                            <a href="{$url}" class="red_link" target="_blank"><xsl:value-of select="@id"/></a>
                        </xsl:if>
                        <xsl:if test="string-length(@templ) = 0">
                            <xsl:value-of select="@id"/>                            
                        </xsl:if>
                        <xsl:if test="$assocsNumber > 1">, </xsl:if>
                        <saxon:assign name="assocsNumber" select="$assocsNumber - 1" />                        
                    </xsl:for-each>
                    <br/>
                </xsl:if>			            
            </xsl:for-each>			        			   	
        </xsl:if>            
    </xsl:template>
    
    <xsl:template name="associations_line">
        <xsl:if test="(($associations = 'true') and (count(./assoc) > 0))">
            <xsl:variable name="assocs" select="./assoc"/>
            <xsl:variable name="tags" select="/ResultsSession/AssocUrls/Tag"/>			        
            <xsl:for-each select="$tags">
                <xsl:variable name="currTag" select="@name"/>
                <xsl:variable name="assocsNumber" select="count($assocs[@tag=$currTag])" saxon:assignable="yes"/>			            
                <xsl:if test="($assocsNumber) > 0">
                    <xsl:value-of select="/ResultsSession/AssocUrls/Tag[@name=$currTag]/@disp"/> :
                    <xsl:for-each select="$assocs[@tag=$currTag]">
                        <xsl:if test="string-length(@templ) > 0">
                            <xsl:variable name="templateId" select="@templ"/>
                            <xsl:variable name="url" select="/ResultsSession/AssocUrls/Url[@id=$templateId]/@url" saxon:assignable="yes"/>
                            <xsl:if test="contains($url, '[%ID%]')">
                                <saxon:assign name="url"><xsl:value-of select="substring-before($url,'[%ID%]')"/><xsl:value-of select="@id"/><xsl:value-of select="substring-after($url,'[%ID%]')"/></saxon:assign>
                            </xsl:if>
                            <xsl:if test="contains($url, '${id}')">
                                <saxon:assign name="url"><xsl:value-of select="substring-before($url,'${id}')"/><xsl:value-of select="@id"/><xsl:value-of select="substring-after($url,'${id}')"/></saxon:assign>
                            </xsl:if>
                            <a href="{$url}" class="red_link" target="_blank"><xsl:value-of select="@id"/></a>
                        </xsl:if>
                        <xsl:if test="string-length(@templ) = 0">
                            <xsl:value-of select="@id"/>                            
                        </xsl:if>
                        <xsl:if test="$assocsNumber > 1">, </xsl:if>
                        <saxon:assign name="assocsNumber" select="$assocsNumber - 1" />                        
                    </xsl:for-each>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </xsl:if>			            
            </xsl:for-each>			        			   	
        </xsl:if>            
    </xsl:template>
        
	
	
	
	
	
	
    <!--xsl:include href="res_build_errors.xsl" /-->
	<!-- =================  print build errors menu ============================ -->
    
    <xsl:template name="display_build_errors_menu">
    
    <xsl:if test="($testing_process_problems) > 0">
    <xsl:if test="($codereview) > 0">
        <xsl:call-template name="display_linked_menu_item">
        <xsl:with-param name="text" select="$RES_PARAMETER_BUILD_ERRORS" />
        <xsl:with-param name="link" select="'#berr'" />
        </xsl:call-template>
   	</xsl:if> 
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print build errors ============================ -->
    
    <xsl:template name="display_build_errors">
    
    <xsl:if test="($testing_process_problems) > 0">
    <br/>
    <xsl:call-template name="build_errors_header"/>
    <br/>    
    
    <xsl:call-template name="testing_process_problems"/>
    <br/>    
    </xsl:if>

    </xsl:template>    
    
    <!-- =================  print build errors header ============================ -->
    
    <xsl:template name="build_errors_header">
        <a name="berr"/>
        <table width="{$width}" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <tr>
               <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                  <td width="25%"></td>
               </xsl:if>
               <td align="center">
                   <div class="header"><xsl:value-of select="$RES_PARAMETER_BUILD_ERRORS"/></div>
               </td>
               <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                  <td align="right" width="25%" valign="bottom">
                  <xsl:if test="($first_back_to_top = 'false')">
                    <xsl:call-template name="back_to_top"/>
                  </xsl:if>
                  <saxon:assign name="first_back_to_top">false</saxon:assign>
                  </td>
               </xsl:if>
            </tr>
        </table>
    </xsl:template>
   
    <!-- =================  testing process problems  ============================ -->
    
    <xsl:template name="testing_process_problems">
    <table width="{$width}" cellpadding='0' cellspacing='0' class="doubleborder" border="0" bordercolor="{$cs_bdrcolor}">
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <xsl:variable name="max_errors_to_show" select="300"/>
    <xsl:variable name="errors_count" select="0" saxon:assignable="yes"/>
    <xsl:variable name="tmp_tested_name" select="''" saxon:assignable="yes"/>
    <xsl:variable name="tmp_error_name" select="''" saxon:assignable="yes"/>		    
    
    <xsl:for-each select="/ResultsSession/*/TestingProcessProblems/*">
    <xsl:sort select="@tested"/>
	    
	    <xsl:if test="(($errors_count) &lt; ($max_errors_to_show))">
	        <xsl:if test="not($tmp_tested_name = @tested)">

			    <tr>
			    <td align="left" style="padding-left:5px">
			    <b><xsl:value-of select="(@tested)"/></b>
			    </td>
			    </tr>
	        </xsl:if>
            <tr><td align="left" style="padding-top:5px;padding-bottom:5px">
    	    <table width="100%" border="0" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <xsl:for-each select="ErrorList/Error">
                <xsl:if test="not($tmp_error_name = @val)">         
                    <tr><td><pre style="margin:5px 5px 3px 5px;white-space:pre-wrap;"><xsl:value-of select="(@val)"/></pre></td></tr>
                    <saxon:assign name="errors_count" select="$errors_count + 1"/>
                </xsl:if>
                <saxon:assign name="tmp_error_name" select="@val"/>
            </xsl:for-each>
            </table>
            </td></tr>
		    
	        <saxon:assign name="tmp_tested_name" select="@tested"/>
   	        <saxon:assign name="tmp_error_name" select="''"/>
	    </xsl:if>
    
    </xsl:for-each>
    
    <xsl:if test="not(($errors_count) &lt; ($max_errors_to_show))">
    <tr><td><pre style="margin:5px 5px 3px 5px;white-space:pre-wrap;"><xsl:value-of select="$RES_PARAMETER_ELLIPSIS"/></pre></td></tr>
    </xsl:if>
    </table>
    </xsl:template>
	
	
	
	
	
	
	
    <!--xsl:include href="res_codereview.xsl" /-->
	<!-- =================  print code review menu ============================ -->
    
    <xsl:template name="display_codereview_menu">
    <xsl:param name="auth"/>
    <xsl:variable name="href" saxon:assignable="yes">#cr</xsl:variable>
    <xsl:if test="$auth">
    	<saxon:assign name="href" select="concat('#cr_',$auth)"/>
    </xsl:if>
        
        <xsl:if test="($codereview) > 0">
            <xsl:call-template name="display_linked_menu_item">
            <xsl:with-param name="text" select="$RES_PARAMETER_CODEREVIEW" />
            <xsl:with-param name="link" select="$href" />
            </xsl:call-template>
        </xsl:if>  
    </xsl:template>
           
    <!-- =================  print code review ============================ -->
    
    <xsl:template name="display_codereview">
        <xsl:if test="($codereview) > 0">
            <br/>
            <xsl:call-template name="codereview_header"/>
            <br/>
            
            <xsl:call-template name="codereview_projects_summary"/>
            <br/>
            
            <xsl:if test="count(/ResultsSession/CodeReview/UndefinedAuthors/UndefinedAuthor) > 0">
                <xsl:call-template name="codereview_undefined_authors"/>
                <br/>
            </xsl:if>
            <xsl:if test="count(/ResultsSession/CodeReview/UnmatchedPaths/UnmatchedPath) > 0">
                <xsl:call-template name="codereview_unmatched_paths"/>
                <br/>
            </xsl:if>
            
            <xsl:if test="($generate_graphs = 'true') and ($cr_history) > 0">
                <br/>
                <xsl:call-template name="generate_graph">
                    <xsl:with-param name="graph" select="/ResultsSession/CodeReview/History/Graph[@id=$cr_graph_id]"/>
                    <xsl:with-param name="img_name" select="concat('cr_',$org_time)"/>
                </xsl:call-template>
            </xsl:if>
            
            <xsl:if test="($authors_details) = 'true'">
                <xsl:call-template name="codereview_authors_summary"/>
                <br/>
            </xsl:if>                        
            
            <xsl:if test="($dev_errors) = 'true'">
                <br/>
                <table width='{$width}' border='0' bordercolor='#999999' cellpadding='0' cellspacing='0'>
                    <xsl:if test="($report_format_mode='pdf')">
                        <xsl:attribute name="cols">80% 1% 19%</xsl:attribute>
                    </xsl:if>                
                    <xsl:call-template name="codereview_summary"/>
                </table>
            </xsl:if>
            
            <xsl:if test="($contexts_details) = 'true'">
                <br/>
                <xsl:call-template name="codereview_tested_files_details"/>        
            </xsl:if>
            
        </xsl:if>
    </xsl:template>
    
    <!-- =================  print codereview tested files details (1)  ============================ -->
    
    <xsl:template name="codereview_tested_files_details">
        <xsl:if test="($cr_details) > 0">
            <table width='100%' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>               
                <tr>
                    <td>
                        <xsl:call-template name="codereview_tested_files_summary"/>
                    </td>
                </tr>
            </table>
        </xsl:if>
    </xsl:template>  
    
    
    <!-- =================  print codereview tested files summary (2) ============================ -->
    
    <xsl:template name="codereview_tested_files_summary">
        
        <xsl:variable name="expand_cr_details" select="'javascript:expandCRDetails()'"/>   
        <xsl:variable name="collapse_cr_details" select="'javascript:collapseCRDetails()'"/>   
        
        <table width='100%' border='0' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <tr><td  align='center'>                
                <table align='center' width="{$width}" border="0" cellpadding="0" cellspacing="0">
                    <xsl:if test="($report_format_mode='pdf')">
                        <xsl:attribute name="cols">100%</xsl:attribute>
                    </xsl:if>               
                    <tr>
                        <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
                            <td width="40%"></td>
                        </xsl:if>
                        <td width="20%" align='center'>
                            <div class="small_header"><xsl:value-of select="$RES_PARAMETER_STANDARDS_TESTED_FILES_DETAILS"/></div>
                            
                        </td>
                        <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">      
                            <td align="right" width="40%">
                                <xsl:call-template name="standard_link_ref">
                                    <xsl:with-param name="href" select="$expand_cr_details"/>
                                    <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
                                    <xsl:with-param name="class">gray_link</xsl:with-param>
                                    <xsl:with-param name="id" select="expand_cr_details"/>
                                    <xsl:with-param name="email_class">red2</xsl:with-param>
                                </xsl:call-template>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:call-template name="standard_link_ref">
                                    <xsl:with-param name="href" select="$collapse_cr_details"/>
                                    <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
                                    <xsl:with-param name="class">gray_link</xsl:with-param>
                                    <xsl:with-param name="id" select="collapse_cr_details"/>
                                    <xsl:with-param name="email_class">red2</xsl:with-param>
                                </xsl:call-template>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <xsl:call-template name="back_to_top"/>
                            </td>
                        </xsl:if> 
                    </tr>
                </table>
            </td></tr>
            <tr><td align="left">
	            <table class="doubleborder" width='{$width}' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
	            <xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">100%</xsl:attribute>
	            </xsl:if>
            	<tr><td>            
                <xsl:if test="($cr_details) > 0">                    
                    <ul class="root" id="cr_foldinglist" style="padding-left: 3px;">
                        
                        <xsl:for-each select="/ResultsSession/CodeReview/CodeReviewDetails/*">
                            <xsl:call-template name="codereview_tested_files_tree">
                                <xsl:with-param name="depth">0</xsl:with-param>
                            </xsl:call-template>
                        </xsl:for-each>
                        
                    </ul>
                </xsl:if>
	            </td></tr>
            	</table>
            </td></tr>
        </table>
    </xsl:template>
    
    <!-- =================  display codereview tree nodes (3) ============================ -->
    
    <xsl:template name="codereview_tested_files_tree">
        <xsl:param name="depth"/>               
        <xsl:variable name="isExpandable" select="boolean(not($report_type = $email_report) and ((string-length(@path) > 0) or  (count(./*) > 0)) )"/>
        
        <xsl:call-template name="codereview_details_tree_node">
            <xsl:with-param name="name" select="@name"/>
            <xsl:with-param name="issues" select="@issues"/>
            <xsl:with-param name="new" select="@new"/>
            <xsl:with-param name="rev" select="@rev"/>            
            <xsl:with-param name="depth" select="$depth"/>
            <xsl:with-param name="expandable" select="$isExpandable"/>
        </xsl:call-template>
        <ul id="cr_foldinglist">            
            <xsl:if test="($depth > 1) and not($report_type = $email_report)">
                <xsl:attribute name="style">display:none</xsl:attribute>
            </xsl:if>
            <xsl:variable name="leafExpandable" select="boolean(not($report_type = $email_report))"/>
            <xsl:variable name="li_id" saxon:assignable="yes">cr_foldheader</xsl:variable>
            <xsl:if test="not($leafExpandable)">
                <saxon:assign name="li_id">item</saxon:assign>
            </xsl:if>
            
            
            <xsl:if test="string-length(@path) > 0">
                <ul id="cr_foldinglist">
                    <li id="{$li_id}">                            
                        <xsl:variable name="path" select="@path"/>
                        <table width="89%" class="details" cellspacing="0" cellpadding='2'>
                            <xsl:if test="($report_format_mode='pdf')">
                                <xsl:attribute name="cols">60% 20% 20%</xsl:attribute>
                            </xsl:if>
                            <xsl:for-each select="/ResultsSession/Authors/Author">
                                <xsl:variable name="auth" select="@name"/>
                                
                                <xsl:variable name="label" saxon:assignable="yes"></xsl:variable>
                                <xsl:variable name="new" saxon:assignable="yes"></xsl:variable>
                                <xsl:variable name="cat_sev_label" saxon:assignable="yes"></xsl:variable>
                                <xsl:variable name="owner" saxon:assignable="yes"></xsl:variable>
                                <xsl:variable name="numOfTasks" saxon:assignable="yes">1</xsl:variable>
                                
                                <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[@path=$path and authors:compare(@owner, $auth)]">
                                    <xsl:sort select="@label"/>                                                                                                                                              
                                    <xsl:if test="count(Thr) > 0">                                        
                                       
                                        <xsl:if test="(count(Thr) = 1) and (count(Thr/ThrEl) = 1)">
                                            <xsl:if test="Thr/ThrEl/@status='Done'">
                                                <xsl:call-template name="codereview_tested_files_tree_row">
                                                    <xsl:with-param name="label" select="@label" />
                                                    <xsl:with-param name="new" select="@new" />
                                                    <xsl:with-param name="owner" select="@owner" />
                                                    <xsl:with-param name="cat_sev_label" select="concat(../../@category,'-',../../@priority)" />
                                                    <xsl:with-param name="numOfTasks" select="$numOfTasks" />
                                                </xsl:call-template>
                                            </xsl:if>
                                        </xsl:if>
                                        
                                        <xsl:for-each select="Thr">
                                            <xsl:variable name="show_file" saxon:assignable="yes">false</xsl:variable>
                                            <xsl:if test="($cat_sev_label = '')">
                                                <saxon:assign name="cat_sev_label" select="concat(@cat,'-',@sev)"/>
                                            </xsl:if>
                                                                                                                                                                               
                                            <xsl:call-template name="print_thread" >
                                                <xsl:with-param name="separator">false</xsl:with-param>                                            
                                                <xsl:with-param name="show_file">false</xsl:with-param>
                                            </xsl:call-template>                                            
                                        </xsl:for-each>
                                    </xsl:if>
                                    <xsl:if test="count(Thr) = 0">                                        
                                        <xsl:if test="not(@role='QAMANAGER')">
                                            <xsl:if test="($cat_sev_label = '')">
                                                <saxon:assign name="cat_sev_label" select="concat(../../@category,'-',../../@priority)"/>                                                                                            
                                            </xsl:if>
                                            <xsl:choose>
                                                <xsl:when test="($label = '')">
                                                    <saxon:assign name="label" select="@label"/>                                            
                                                    <saxon:assign name="new" select="@new"/>
                                                    <saxon:assign name="owner" select="@owner"/>
                                                </xsl:when>
                                                <xsl:when test="($label = @label) and ($new = @new)">
                                                    <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
                                                </xsl:when>
                                                <xsl:otherwise>                                                                                                                                                                             
                                                    <xsl:call-template name="codereview_tested_files_tree_row">
                                                        <xsl:with-param name="label" select="$label" />
                                                        <xsl:with-param name="new" select="$new" />
                                                        <xsl:with-param name="owner" select="$owner" />
                                                        <xsl:with-param name="cat_sev_label" select="$cat_sev_label" />
                                                        <xsl:with-param name="numOfTasks" select="$numOfTasks" />
                                                    </xsl:call-template>
                                                    <saxon:assign name="numOfTasks" select="1"/>
                                                    <saxon:assign name="label" select="@label"/>
                                                    <saxon:assign name="owner" select="@owner"/>
                                                </xsl:otherwise>                                        
                                            </xsl:choose>
                                        </xsl:if>
                                    </xsl:if>
                                </xsl:for-each>
                                <xsl:if test="not($label='')">
                                    <xsl:call-template name="codereview_tested_files_tree_row">
                                        <xsl:with-param name="label" select="$label" />
                                        <xsl:with-param name="new" select="$new" />
                                        <xsl:with-param name="owner" select="$owner" />
                                        <xsl:with-param name="cat_sev_label" select="$cat_sev_label" />
                                        <xsl:with-param name="numOfTasks" select="$numOfTasks" />
                                    </xsl:call-template>
                                </xsl:if>
                            </xsl:for-each>
                        </table>
                    </li>
                </ul>	
            </xsl:if> 
            
            
            <xsl:for-each select="./*">
                <xsl:sort select="@name"/>                
                <xsl:call-template name="codereview_tested_files_tree">
                    <xsl:with-param name="depth" select="$depth + 1"/>
                </xsl:call-template>
            </xsl:for-each>
        </ul>		
    </xsl:template>
    
    <!-- =================  codereview_tested_files_tree_row  ============================ -->
    
    <xsl:template name="codereview_tested_files_tree_row">
        <xsl:param name="label"></xsl:param>
        <xsl:param name="new"></xsl:param>
        <xsl:param name="owner"></xsl:param>
        <xsl:param name="cat_sev_label"></xsl:param>        
        <xsl:param name="numOfTasks"></xsl:param>
        <tr>
            <td><xsl:value-of select="$label"/>                                            
                <xsl:if test="$new='true'">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>(new)                                        
                </xsl:if>                
                <xsl:if test="($numOfTasks &gt; 1)">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    [<xsl:value-of select="($numOfTasks)"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:value-of select="$RES_PARAMETER_TASKS_LOWERCASE"/>]
                </xsl:if>
            </td>
            <td class="fixed_width" align="left" ><xsl:value-of select="$owner"/>                                                                                   
            </td>                                                        
            <td class="fixed_width" align="right">
                <font class="gray"><xsl:value-of select="$cat_sev_label"/></font>
            </td>
        </tr>
    </xsl:template>
    
    <!-- =================  print codereview details tree node (4) ============================ -->
    
    <xsl:template name="codereview_details_tree_node">
        <xsl:param name="name"/>
        <xsl:param name="issues"/>
        <xsl:param name="new"/>
        <xsl:param name="rev"/>
        <xsl:param name="depth"/>
        <xsl:param name="expandable"/>               
        
        <xsl:variable name="li_id" saxon:assignable="yes">cr_foldheader</xsl:variable>
        <xsl:if test="not($expandable)">
            <saxon:assign name="li_id">item</saxon:assign>
        </xsl:if>
        
        <xsl:variable name="font_color" saxon:assignable="yes" select="$green_color"/>
        <xsl:if test="(issues > 0)">
            <saxon:assign name="font_color" select ="$red_color"/>
        </xsl:if>
        
        <li id="{$li_id}">
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:if test="$expandable = 'true'">
                <font color="{$expand_color}">+</font>
            </xsl:if>
            <xsl:if test="not($expandable = 'true')">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>[<b><xsl:value-of
                select="($new)"/></b>/<b><xsl:value-of select="$rev"/></b>/<b><xsl:value-of select="$issues"/></b>]                
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <b><xsl:value-of select="($name)"/></b>	
        </li>    
        
    </xsl:template>
    
    
    <!-- =================  print codereview summary  ============================ -->
    
    <xsl:template name="codereview_summary">
        <xsl:for-each select="/ResultsSession/Authors/Author">            
            <xsl:call-template name="codereview_summary_details">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
                <xsl:with-param name="mode">summary</xsl:with-param>
            </xsl:call-template>            
        </xsl:for-each> 
    </xsl:template>  
    
    <!-- =================  print codereview summary details ===================== -->
    
    <xsl:template name="codereview_summary_details">
        <xsl:param name="auth"/>
        <xsl:param name="authid"/>
        <xsl:param name="mode"/>
        <xsl:variable name="totErrs" select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='true'])"/>                
        <xsl:if test="$totErrs > 0 ">
            <tr>
            	<td style="padding-left:20px;" align="left" nowrap="nowrap" colspan="2">
			    <b><xsl:value-of select="($auth)"/></b>
			    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
			    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>	    	    			    
                <xsl:value-of select="$RES_PARAMETER_PENDING_ISSUES" />	                
			    
			    :<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($totErrs)"/>
			    </td>
			    <td style="padding-right:20px;" align="right" nowrap="true">
 	  	            <xsl:if test="not($report_type = $email_report)">
                       <xsl:call-template name="back_to_top"/>
                    </xsl:if>
			    </td>	             
            </tr>
            <tr>
            <td colspan="3" align="center">    
			<table class="doubleborder" bordercolor="{$cr_bdrcolor}" aligh="center" width="100%" rules="none">
			<xsl:if test="($report_format_mode='pdf')">
                        <xsl:attribute name="cols">80% 1% 19%</xsl:attribute>
                    </xsl:if>   
	            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='true']/Thr">                
	                <xsl:call-template name="print_thread" >
	                    <xsl:with-param name="separator">true</xsl:with-param>    
	                    <xsl:with-param name="show_file">true</xsl:with-param>
	                </xsl:call-template>                 
	            </xsl:for-each>
            </table>            
            </td>
            </tr>
        </xsl:if>
    </xsl:template>        
    
   <xsl:template name="print_thread">
        <xsl:param name="separator"></xsl:param>
        <xsl:param name="show_file"></xsl:param>
        
        <xsl:if test="$show_file='true'">
            <tr>
                <td style="padding-left:10px"><b><xsl:value-of select="../@path"/></b>
                    <xsl:variable name="rev" select="@rev"/>
                    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <font class="gray"><xsl:value-of select="($rev)"/></font>
                    </xsl:if>            
                </td>
                <xsl:if test="($report_format_mode='pdf')">
                    <td align="left"></td>
                    <td align="right"><font class="gray"><xsl:value-of select="@cat"/>-<xsl:value-of select="@sev"/></font></td>
                </xsl:if> 
                <xsl:if test="not ($report_format_mode='pdf')">
                    <td class="fixed_width"  align="left"></td>
                    <td style="padding-right:10px" class="fixed_width"  align="right"><font class="gray"><xsl:value-of select="@cat"/>-<xsl:value-of select="@sev"/></font></td>
                </xsl:if>
            </tr>
        </xsl:if>
        <xsl:for-each select="ThrEl">                                                       
            <tr>
                <xsl:if test="$show_file='true'">
                    <td style="padding-left:10px;padding-right:10px" colspan="3"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="@status"/> from <b><xsl:value-of select="@user"/></b> (<xsl:value-of select="textutil:lowercase(@role)"/>) at <xsl:value-of select="@date"/></td>
                </xsl:if>
                <xsl:if test="not ($show_file='true')">
                    <td style="padding-left:10px"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="@status"/> from <b><xsl:value-of select="@user"/></b> (<xsl:value-of select="textutil:lowercase(@role)"/>) at <xsl:value-of select="@date"/></td>               
                    <td class="fixed_width"  align="right"></td>
                    <td style="padding-right:10px" class="fixed_width"  align="right"><font class="gray"><xsl:value-of select="../@cat"/>-<xsl:value-of select="../@sev"/></font></td>
                </xsl:if>                
            </tr>
            <xsl:if test="string-length(Comment/text()) > 0">
                <tr>
                    <td colspan="3">
                        <div style="margin: 10px 0px 10px 20px;">
                            <pre style="padding: 5px; font-style: italic;"><xsl:value-of select="Comment/text()"/></pre>
                        </div></td>                     
                </tr>     
            </xsl:if>
            <xsl:if test="not (string-length(Comment/text()) > 0)">
                <tr>
                    <td colspan="3"><br/></td>
                </tr>
            </xsl:if>
        </xsl:for-each>        
    </xsl:template>
    
    <!-- =================  print code review header ============================ -->
    
    <xsl:template name="codereview_header">
        <xsl:param name="ref"/>
        <xsl:if test="not(string-length($ref) > 0)">
            <a name="cr"/>
        </xsl:if>
        <xsl:if test="string-length($ref) > 0">
            <a name="{$ref}"/>
        </xsl:if>
        <table  width='{$width}' border='0' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
            </xsl:if>
            <tr>
                <td width="15%"></td>
                <td align="center">                    
                    <div class="header"><xsl:value-of select="$RES_PARAMETER_CODEREVIEW"/></div>
                </td>
                <td width="15%" align="right" valign="bottom">
	  	           <xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
                      <xsl:call-template name="back_to_top"/>
                   </xsl:if>
   		           <saxon:assign name="first_back_to_top">false</saxon:assign>
                </td>
            </tr>
        </table>
        
    </xsl:template>
    
    <!-- =================  codereview_projects_summary ============================ -->
    
    <xsl:template name="codereview_projects_summary">
        <table class="singleborder" width='{$width}' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">55% 15% 15% 15%</xsl:attribute>
            </xsl:if>
            <xsl:call-template name="projects_summary_table_header" />
            <xsl:call-template name="codereview_project_list"/>
        </table>
    </xsl:template> 
    
    <!-- =================  projects summary table header ================================== -->
    
    <xsl:template name="projects_summary_table_header">       
        <tr bgcolor="{$cr_bcolor}">
            <td class="singleborder" width="50%" align="center" rowspan="2">
                <b><xsl:value-of select="$RES_PARAMETER_PROJECT_NAME"/></b><br/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>
            <td class="singleborder" colspan="3" align='center'>
                <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
            </td>
        </tr>
        <tr bgcolor="{$cr_bcolor}">            
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_NEW"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_PENDING_REVIEWS"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_PENDING_ISSUES"/>
            </td>
        </tr>
    </xsl:template>
    
    <!-- =================  summary table header ================================== -->
    
    <xsl:template name="summary_table_header">        
        <tr bgcolor="{$cr_bcolor}">
            <td class="singleborder" width="50%" align="center" rowspan="2">
                <b><xsl:value-of select="$RES_PARAMETER_AUTHOR"/></b><br/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>
            <td class="singleborder" colspan="5" align='center'>
                <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
            </td>
        </tr>
        <tr bgcolor="{$cr_bcolor}">
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_CREATED"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_NEW"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_PENDING_REVIEWS"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_PENDING_ISSUES"/>
            </td>
            <td class="singleborder" align='center' width='10%'>
                <xsl:value-of select="$RES_PARAMETER_CR_MONITORED"/>
            </td>
        </tr>
    </xsl:template>
    <!-- =================  codereview_authors_summary ============================ -->
    
    <xsl:template name="codereview_authors_summary">
        <xsl:call-template name="authors_header" />
        <table align="center" class="singleborder" width='{$authors_width}' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">50% 10% 10% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <xsl:call-template name="summary_table_header" />
            <xsl:call-template name="codereview_author_list"/>
        </table>
    </xsl:template> 
    
    <!-- =================  codereview_undefined_authors ============================ -->
    
    <xsl:template name="codereview_undefined_authors">
        <table class="doubleborder" width='{$width}' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <tr bgcolor="{$cr_bcolor}">
                <td width="100%" align="center">
                    <b><xsl:value-of select="$RES_PARAMETER_UNDEFINED_AUTHORS"/></b>
                </td>
            </tr>
            
            <xsl:variable name="first" saxon:assignable="yes">true</xsl:variable>
            <tr><td width="100%" align='left'>
                <xsl:for-each select="/ResultsSession/CodeReview/UndefinedAuthors/UndefinedAuthor">
                    <xsl:if test="($first = 'false')">,</xsl:if>
                    <xsl:value-of select="' '" disable-output-escaping="yes"/><xsl:value-of select="@name"/>
                    <saxon:assign name="first">false</saxon:assign>
                </xsl:for-each>
            </td></tr>
            
        </table>
    </xsl:template>     
    
    <!-- =================  codereview_unmatched_paths ============================ -->
    
    <xsl:template name="codereview_unmatched_paths">
        <table width='{$width}' border='1' bordercolor='{$cr_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <tr bgcolor="{$cr_bcolor}">
                <td width="100%" align="center">
                    <b><xsl:value-of select="$RES_PARAMETER_UNMATCHED_PATHS"/></b>
                </td>
            </tr>
            
            <xsl:variable name="firstName" saxon:assignable="yes">true</xsl:variable>
            <xsl:variable name="currentName" saxon:assignable="yes"></xsl:variable>
            <tr><td width="100%" align='left'>
                <xsl:for-each select="/ResultsSession/CodeReview/UnmatchedPaths//UnmatchedPath[@name]">
                    <xsl:sort select="@name"/>
                    
                    <xsl:if test="(@name != $currentName)">
                        <saxon:assign name="currentName">
                            <xsl:value-of select="@name"/>
                        </saxon:assign>
                        
                        <xsl:if test="($firstName = 'false')">
                            <br />
                        </xsl:if>
                        
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <xsl:value-of select="@name"/>:
                        
                        <xsl:variable name="firstPath" saxon:assignable="yes">true</xsl:variable>          
                        <xsl:for-each select="/ResultsSession/CodeReview/UnmatchedPaths//UnmatchedPath[@name=($currentName)]">
                            <xsl:sort select="@path"/>
                            <xsl:if test="($firstPath = 'false')">,
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            </xsl:if>
                            <xsl:value-of select="@path"/>
                            
                            <saxon:assign name="firstPath">false</saxon:assign>
                        </xsl:for-each>
                    </xsl:if>
                    
                    <saxon:assign name="firstName">false</saxon:assign>
                </xsl:for-each>
            </td></tr>
            
        </table>
    </xsl:template>     
    
    <!-- =================  print code review auth list ============================ -->
    
    <xsl:template name="codereview_author_list">
        <xsl:for-each select="/ResultsSession/Authors/Author[not (authors:compare(@name, preceding-sibling::node()/@name))]">
            <xsl:variable name="auth" select="@name"/>
            <xsl:variable name="active_user_cr_created_tasks" 
                select="count(/ResultsSession/CodeReview/ScannerReviews/Review/CreatedTasks/Task[authors:compare(@owner, $auth) and @new='true' and @active='true'])"/>
            <xsl:variable name="active_user_cr_pending_tasks" 
                select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @active='true'])"/>
            <xsl:variable name="active_user_cr_monitor_tasks" 
                select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and @role='QAMANAGER' and @active='true'])"/>
            
            <xsl:if test="$active_user_cr_created_tasks or $active_user_cr_pending_tasks or $active_user_cr_monitor_tasks">
                <xsl:call-template name="codereview_author_info">
                    <xsl:with-param name="auth" select="($auth)"/>
                    <xsl:with-param name="authid" select="@id"/>
                </xsl:call-template>
            </xsl:if>
            
        </xsl:for-each>  
    </xsl:template> 
    
    <!-- =================  print code review project list ============================ -->
    
    <xsl:template name="codereview_project_list">
        
        <xsl:for-each select="/ResultsSession/CodeReview/CodeReviewDetails/Total/Project">
            <xsl:sort select="@name"/>
                
            <tr>
                <td class="singleborder" align="left">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>                    
                    <xsl:value-of select="(@name)"/>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>   
                
                <td class="singleborder" align="right">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:value-of select="(@new)"/>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>
                
                <td class="singleborder" align="right">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:value-of select="(@rev)"/>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>   
                
                <td class="singleborder" align="right">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:value-of select="(@issues)"/>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>                 
            </tr>            
            
        </xsl:for-each>  
    </xsl:template>
    
    <!-- =================  print code review auth info ============================ -->
    
    <xsl:template name="codereview_author_info">
        <xsl:param name="auth"/>
        <xsl:param name="authid"/>
        
        <xsl:variable name="user_created_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/CreatedTasks/Task[authors:compare(@owner, $auth) and @new='true'])"/>
        <xsl:variable name="user_new_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @new='true'])"/>
        <xsl:variable name="user_pending_reviews" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='false'])"/>
        <xsl:variable name="user_pending_issues" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='true'])"/>
        <xsl:variable name="user_monitor_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and @role='QAMANAGER'])"/>
        
        <xsl:variable name="link_class" saxon:assignable="yes">blue_link</xsl:variable>
        <xsl:variable name="font_class" saxon:assignable="yes">blue</xsl:variable>
        
        <xsl:variable name="author_all_tasks" select="($user_created_tasks) + ($user_new_tasks) + ($user_pending_reviews) + ($user_pending_issues) + ($user_monitor_tasks)"/>
        
        <xsl:if test="($author_all_tasks = 0)">
            <saxon:assign name="font_class">green</saxon:assign>
        </xsl:if>
        <tr>
            <td class="singleborder" align="left">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:if test="($report_type) = ($tcm_report)">
	                <xsl:if test="($author_all_tasks) > 0">
	                    
	                    <xsl:if test="($dev_reports = 'true')">     
	                        <xsl:variable name="dev_rep_name" select="concat($dev_reports_prefix,$authid,'.html')"/>
	                        <xsl:variable name="href" select="concat('javascript:openDevReport(',$qt,$dev_rep_name,$qt,')')"/>                               
	                        <xsl:call-template name="standard_link_ref">
	                            <xsl:with-param name="href" select="($href)"/>
	                            <xsl:with-param name="label" select="($auth)"/>
	                            <xsl:with-param name="class" select="($link_class)"/>
	                        </xsl:call-template>
	                    </xsl:if>
	                    
	                    <xsl:if test="(($dev_errors) = 'true') and ($dev_reports = 'false')">    
	                        <a class="{$link_class}" href="#cr_{$authid}">
	                            <xsl:value-of select="($auth)"/>
	                        </a>
	                    </xsl:if>
	                    
	                    <xsl:if test="(($dev_errors) = 'false') and ($dev_reports = 'false')">
	                        <font class="{$font_class}">
	                            <xsl:value-of select="($auth)"/>
	                        </font>
	                    </xsl:if>   
	                    
	                </xsl:if>
	                
	                <xsl:if test="not(($author_all_tasks) > 0)">
	                    <font class="{$font_class}">
	                        <xsl:value-of select="($auth)"/>
	                    </font>
	                </xsl:if>
                </xsl:if>
                <xsl:if test="($report_type) = ($email_report)">
	                <xsl:if test="($user_pending_issues) > 0">	                    	                    	                  
	                    <xsl:if test="($dev_errors) = 'true'">    
	                        <a class="{$link_class}" href="#cr_{$authid}">
	                            <xsl:value-of select="($auth)"/>
	                        </a>
	                    </xsl:if>
	                    
	                    <xsl:if test="($dev_errors) = 'false'">
	                        <font class="{$font_class}">
	                            <xsl:value-of select="($auth)"/>
	                        </font>
	                    </xsl:if>   
	                    
	                </xsl:if>
	                <xsl:if test="not(($user_pending_issues) > 0)">
	                    <font class="{$font_class}">
	                        <xsl:value-of select="($auth)"/>
	                    </font>
	                </xsl:if>
                </xsl:if>
                
                <xsl:if test="($report_type) = ($disk_report)">
	                <xsl:if test="($author_all_tasks) > 0">	                    
	                    <xsl:if test="($dev_reports) = 'true'">     
	                        <xsl:variable name="author_html" select="concat($dev_reports_prefix,$authid,'.html#cr_',$authid)"/>
	                        <xsl:variable name="href" saxon:assignable="yes" select="concat('javascript:openWin(',$qt,$author_html,$qt,')')"/>
	                        <xsl:call-template name="standard_link_ref">
	                            <xsl:with-param name="href" select="($href)"/>
	                            <xsl:with-param name="label" select="($auth)"/>
	                            <xsl:with-param name="class" select="($link_class)"/>
	                        </xsl:call-template>
	                    </xsl:if>	                       	                 
	                </xsl:if>
	                
	                <xsl:if test="not(($author_all_tasks) > 0)">
	                    <font class="{$font_class}">
	                        <xsl:value-of select="($auth)"/>
	                    </font>
	                </xsl:if>
                </xsl:if>                                              
                
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
            
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($user_created_tasks)"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>
            
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($user_new_tasks)"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
            
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($user_pending_reviews)"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
            
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($user_pending_issues)"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
            
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($user_monitor_tasks)"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>
            
        </tr>
    </xsl:template> 
    
    <!-- =================  codereview author details info ============================ -->
    
    <xsl:template name="codereview_author_details_info">
        <xsl:param name="auth"/>    
        <xsl:param name="authid"/>
        
        <xsl:variable name="user_created_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/CreatedTasks/Task[authors:compare(@owner, $auth) and @new='true'])"/>
        <xsl:variable name="user_new_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @new='true'])"/>
        <xsl:variable name="user_pending_reviews" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='false'])"/>
        <xsl:variable name="user_pending_issues" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='true'])"/>
        <xsl:variable name="user_monitor_tasks" 
            select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and @role='QAMANAGER'])"/>
        
        
        <xsl:variable name="author_cr_history" select="count(/ResultsSession/CodeReview/History/Graph[@id=$cr_graph_id]/Authors/Author[authors:compare(@name, $auth)]/X)"/>        
        <xsl:if test="($generate_graphs = 'true') and ($author_cr_history) > 0">
            <xsl:call-template name="generate_graph">
                <xsl:with-param name="graph" select="/ResultsSession/CodeReview/History/Graph[@id=$cr_graph_id]"/>
                <xsl:with-param name="img_name" select="concat('cr_',$authid,'_',$org_time)"/>
                <xsl:with-param name="auth" select="$auth"/>
            </xsl:call-template>
            <br/>
        </xsl:if>
        
        <table width="{$width}" cellpadding="0" cellspacing="0" border="0">
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
            </xsl:if>
            
            <tr>						  
		    	<xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="number" select="$user_created_tasks"/>
		    		<xsl:with-param name="message" select="$RES_PARAMETER_CREATED_REVIEWS"/>
		    		<xsl:with-param name="anchor" select="concat('cr_created_',$auth)"/>    		    		
		   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
		    </tr>
         	
            <xsl:variable name="label" saxon:assignable="yes"></xsl:variable>
            <xsl:variable name="numOfTasks" saxon:assignable="yes">1</xsl:variable>
            
            <xsl:if test="$user_created_tasks &gt; 0">
	    <tr>
            	<td colspan="3" align="center">
   				<table aligh="center" width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor="{$cs_bdrcolor}" rules="none" cellpadding="0" cellspacing="0">
   				<xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
	            </xsl:if>
   				   
            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/CreatedTasks/Task[authors:compare(@owner, $auth) and @new='true']">
                <xsl:sort select="@label"/>
                <xsl:choose>
                    <xsl:when test="($label = '')">
                        <saxon:assign name="label" select="@label"/>
                        
                    </xsl:when>
                    <xsl:when test="($label = @label)">
                        <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:call-template name="codereview_author_details_info_row">
                            <xsl:with-param name="label" select="($label)"/>
                            <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                        </xsl:call-template>
                        
                        <saxon:assign name="numOfTasks" select="1"/>
                        <saxon:assign name="label" select="@label"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:for-each>
            <xsl:if test="not($label='')">
                <xsl:call-template name="codereview_author_details_info_row">
                    <xsl:with-param name="label" select="($label)"/>
                    <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                </xsl:call-template>
            </xsl:if>
            
			</table>
				</td>
            </tr>
            </xsl:if>
            <tr>
                <td colspan="3"><br/></td>
            </tr>
                   
		    <tr>     				   		    
		    	<xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="anchor" select="concat('cr_new_',$auth)"/>
		    		<xsl:with-param name="number" select="$user_new_tasks"/>
		    		<xsl:with-param name="message" select="$RES_PARAMETER_NEW_REVIEWS"/>    		    		
		   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
		    </tr>	              
            
            <xsl:if test="$user_new_tasks &gt; 0">
	    <tr>
            	<td colspan="3" align="center">
   				<table aligh="center" width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor="{$cs_bdrcolor}" rules="none" cellpadding="0" cellspacing="0">
	   				<xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
	            </xsl:if>
   				
            <saxon:assign name="label" select="''"/>
            <saxon:assign name="numOfTasks" select="1"/>
            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @new='true']">
                <xsl:sort select="@label"/>
                <xsl:choose>
                    <xsl:when test="($label = '')">
                        <saxon:assign name="label" select="@label"/>
                        
                    </xsl:when>
                    <xsl:when test="($label = @label)">
                        <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
                        
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:call-template name="codereview_author_details_info_row">
                            <xsl:with-param name="label" select="($label)"/>
                            <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                        </xsl:call-template>
                        
                        <saxon:assign name="numOfTasks" select="1"/>
                        <saxon:assign name="label" select="@label"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:for-each>
            <xsl:if test="not($label='')">
                <xsl:call-template name="codereview_author_details_info_row">
                    <xsl:with-param name="label" select="($label)"/>
                    <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                </xsl:call-template>
            </xsl:if>
            
            </table>
				</td>
            </tr>
            </xsl:if>
            <tr>
                <td colspan="3"><br/></td>
            </tr>    
            
            <!-- Pending reviews -->
            
            <tr>     				   
		    	<xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="anchor" select="concat('cr_pending_revs_',$auth)"/>
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="number" select="$user_pending_reviews"/>
		    		<xsl:with-param name="message" select="$RES_PARAMETER_PENDING_REVIEWS"/>    		    		
		   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
		    </tr>		               
            
            <xsl:if test="$user_pending_reviews &gt; 0">
            <tr>
            	<td colspan="3" align="center">
   				<table aligh="center" width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor="{$cs_bdrcolor}" rules="none" cellpadding="0" cellspacing="0">
   				<xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
	            </xsl:if>
   				
            <saxon:assign name="label" select="''"/>
            <saxon:assign name="numOfTasks" select="1"/>
            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='false']">
                <xsl:sort select="@label"/>
                <xsl:choose>
                    <xsl:when test="($label = '')">
                        <saxon:assign name="label" select="@label"/>
                        
                    </xsl:when>
                    <xsl:when test="($label = @label)">
                        <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
                        
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:call-template name="codereview_author_details_info_row">
                            <xsl:with-param name="label" select="($label)"/>
                            <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                        </xsl:call-template>
                        
                        <saxon:assign name="numOfTasks" select="1"/>
                        <saxon:assign name="label" select="@label"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:for-each>
            <xsl:if test="not($label='')">
                <xsl:call-template name="codereview_author_details_info_row">
                    <xsl:with-param name="label" select="($label)"/>
                    <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                </xsl:call-template>
            </xsl:if>
            
            </table>
				</td>
            </tr>
            </xsl:if>
            <tr>
                <td colspan="3"><br/></td>
            </tr>
            
            <!-- Pending issues -->
            
            <tr>     				   
		    	<xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="anchor" select="concat('cr_pending_issues_',$auth)"/>
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="number" select="$user_pending_issues"/>
		    		<xsl:with-param name="message" select="$RES_PARAMETER_PENDING_ISSUES"/>    		    		
		   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
		    </tr>
		      
            <xsl:if test="$user_pending_issues &gt; 0">
		      <tr>
            	<td colspan="3" align="center">
   				<table aligh="center" width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor="{$cs_bdrcolor}" rules="none" cellpadding="0" cellspacing="0">
   				<xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
	            </xsl:if>                     
            <saxon:assign name="label" select="''"/>
            <saxon:assign name="numOfTasks" select="1"/>
            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and (@role='REVIEWER' or @role='OWNER') and @issue='true']">
                <xsl:sort select="@label"/>
                <xsl:choose>
                    <xsl:when test="($label = '')">
                        <saxon:assign name="label" select="@label"/>
                        
                    </xsl:when>
                    <xsl:when test="($label = @label)">
                        <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
                        
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:call-template name="codereview_author_details_info_row">
                            <xsl:with-param name="label" select="($label)"/>
                            <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                        </xsl:call-template>
                        
                        <saxon:assign name="numOfTasks" select="1"/>
                        <saxon:assign name="label" select="@label"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:for-each>
            <xsl:if test="not($label='')">
                <xsl:call-template name="codereview_author_details_info_row">
                    <xsl:with-param name="label" select="($label)"/>
                    <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
                </xsl:call-template>
            </xsl:if>
            </table>
				</td>
            </tr>
            </xsl:if>
            <tr>
                <td colspan="3"><br/></td>
            </tr>
            
            <!-- Monitor tasks -->
            <tr>     				   
		    	<xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="anchor" select="concat('cr_monitored_',$auth)"/>
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="number" select="$user_monitor_tasks"/>
		    		<xsl:with-param name="message" select="$RES_PARAMETER_MONITOR_REVIEWS"/>    		    		
		   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
		    </tr>
		               
            <xsl:if test="$user_monitor_tasks &gt; 0">
            <tr>
            	<td colspan="3" align="center">
   				<table aligh="center" width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor="{$cs_bdrcolor}" rules="none" cellpadding="0" cellspacing="0">
   				<xsl:if test="($report_format_mode='pdf')">
	                <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
	            </xsl:if>
   				                
            <saxon:assign name="label" select="''"/>
            <saxon:assign name="numOfTasks" select="1"/>
            
	            <xsl:for-each select="/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[authors:compare(@owner, $auth) and @role='QAMANAGER']">
	                <xsl:sort select="@label"/>
	                <xsl:choose>
	                    <xsl:when test="($label = '')">
	                        <saxon:assign name="label" select="@label"/>
	                        
	                    </xsl:when>
	                    <xsl:when test="($label = @label)">
	                        <saxon:assign name="numOfTasks" select="$numOfTasks + 1"/>
	                        
	                    </xsl:when>
	                    <xsl:otherwise>
	                        <xsl:call-template name="codereview_author_details_info_row">
	                            <xsl:with-param name="label" select="($label)"/>
	                            <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
	                        </xsl:call-template>
	                        
	                        <saxon:assign name="numOfTasks" select="1"/>
	                        <saxon:assign name="label" select="@label"/>
	                    </xsl:otherwise>
	                </xsl:choose>
	            </xsl:for-each>
	            <xsl:if test="not($label='')">
	                <xsl:call-template name="codereview_author_details_info_row">
	                    <xsl:with-param name="label" select="($label)"/>
	                    <xsl:with-param name="numOfTasks" select="($numOfTasks)"/>
	                </xsl:call-template>
	            </xsl:if>
                </table>
				</td>
            </tr>
            </xsl:if>

            <tr>
                <td colspan="3"><br/></td>
            </tr>
            
            <xsl:call-template name="codereview_summary_details">
                <xsl:with-param name="auth" select='($auth)'/>
                <xsl:with-param name="authid" select='($authid)'/>
                <xsl:with-param name="mode"></xsl:with-param>
            </xsl:call-template>
            
        </table>
        
        
        
    </xsl:template>
    
    <xsl:template name="codereview_author_details_info_row">
        <xsl:param name="label"/>
        <xsl:param name="numOfTasks"/>
        <tr>
            <td style="padding-left:10px">
                <xsl:value-of select="($label)"/>
            </td>
            <td></td>
            <xsl:call-template name="num_of_tasks">
                <xsl:with-param name="numOfTasks" select="$numOfTasks" />
            </xsl:call-template>
        </tr>
    </xsl:template>
    
    
    <xsl:template name="num_of_tasks">
        <xsl:param name="numOfTasks"/>
        <td style="padding-right:10px" class="fixed_width" align="right">
            <xsl:value-of select="($numOfTasks)"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:if test="($numOfTasks = 1)">
                <xsl:value-of select="$RES_PARAMETER_TASK_LOWERCASE"/>
            </xsl:if>
            <xsl:if test="not($numOfTasks = 1)">
                <xsl:value-of select="$RES_PARAMETER_TASKS_LOWERCASE"/>
            </xsl:if>
        </td>
    </xsl:template>
	
	
	
	
	
	
	
	
    <!--xsl:include href="res_metrics.xsl" /-->
	<!-- =================  print metrics menu ============================ -->
    
    <xsl:template name="display_metrics_menu">
    
    <xsl:if test="($metrics) > 0">
    <xsl:call-template name="display_linked_menu_item">
  	 <xsl:with-param name="text" select="$RES_PARAMETER_METRICS" />
     <xsl:with-param name="link" select="'#met'" />
    </xsl:call-template>	       
    </xsl:if>
    </xsl:template>

    <!-- =================  print metrics ============================ -->
    
    <xsl:template name="display_metrics">
    <xsl:if test="($metrics_nmb) > 0">
    <br/>
    <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
    	<xsl:call-template name="metrics_header"/>
    	<xsl:call-template name="global_metrics"/>
    <br/>
    </xsl:if>
    </xsl:if>
    </xsl:template>    
	
    <!-- =================  print metrics header ============================ -->
    
    <xsl:template name="metrics_header">
       <a name="met"></a>
       <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
          <xsl:if test="($report_format_mode='pdf')">
             <xsl:attribute name="cols">100%</xsl:attribute>
          </xsl:if>
          <tr>
             <td>
                <table width="100%" border="0" cellpadding="0" cellspacing="0">
                   <xsl:if test="($report_format_mode='pdf')">
                      <xsl:attribute name="cols">100%</xsl:attribute>
                   </xsl:if>               
                   <tr>
                      <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
                         <td width="40%"></td>
                      </xsl:if>
                      <td align="center" width="20%">
                         <div class="small_header">
                            <xsl:value-of select="$RES_PARAMETER_METRICS"/>
                         </div>
                      </td>       
                      <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                         <td align="right"  width="40%">
                            <xsl:variable name="expand_metrics_details" select="'javascript:expandMetricsDetails()'"/>   
                            <xsl:variable name="collapse_metrics_details" select="'javascript:collapseMetricsDetails()'"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="standard_link_ref">
                               <xsl:with-param name="href" select="$expand_metrics_details"/>
                               <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
                               <xsl:with-param name="class">gray_link</xsl:with-param>
                               <xsl:with-param name="id" select="expand_metrics_details"/>
                               <xsl:with-param name="email_class">red2</xsl:with-param>
                            </xsl:call-template>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="standard_link_ref">
                               <xsl:with-param name="href" select="$collapse_metrics_details"/>
                               <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
                               <xsl:with-param name="class">gray_link</xsl:with-param>
                               <xsl:with-param name="id" select="collapse_metrics_details"/>
                               <xsl:with-param name="email_class">red2</xsl:with-param>
                            </xsl:call-template>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:call-template name="back_to_top"/>
                         </td>
                      </xsl:if> 
                   </tr>
                </table>
             </td>
          </tr>
       </table>
    </xsl:template>
    
    <!-- =================  global_metrics ============================ -->
    
    <xsl:template name="global_metrics">
    <xsl:if test="not($metrics_nmb > 0)">
        <xsl:if test="$metrics_inv_symbols = 'true'">
        <b><xsl:value-of select="$RES_PARAMETER_NO_ESTIMABLE_CONTEXT"/></b>
        </xsl:if>
        <xsl:if test="not($metrics_inv_symbols = 'true')">
        <b><xsl:value-of select="$RES_PARAMETER_NOT_SUPPORTED_SYMBOLS_DURING_ESTIMATION"/></b>
        </xsl:if>
    </xsl:if>
    <xsl:if test="($metrics_nmb > 0)">
    <xsl:if test="$metrics_inv_symbols = 'true'">
        <b><xsl:value-of select="$RES_PARAMETER_INVALID_SYMBOLS_DURING_ESTIMATION"/></b><br/><br/>
    </xsl:if>
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
       <xsl:if test="($report_format_mode='pdf')">
          <xsl:attribute name="cols">100%</xsl:attribute>
       </xsl:if>
    
    
    <xsl:variable name="containsAnyData" saxon:assignable="yes">false</xsl:variable>
    <xsl:variable name="infosListCheck" select="/ResultsSession/Metrics/Metric//Info[@disp]"/>
    <xsl:variable name="curr_symbol" saxon:assignable="yes"/>
	<xsl:for-each select="$infosListCheck">             
       <xsl:if test="not((@elem) = ($curr_symbol))">
          <saxon:assign name="curr_symbol" select="@elem"/>
          <xsl:variable name="infosListForSymbol" select="$infosListCheck[@elem=($curr_symbol)]"/>
          <xsl:if test="count($infosListForSymbol) > 0">
             <saxon:assign name="containsAnyData">true</saxon:assign>
          </xsl:if>
       </xsl:if>
    </xsl:for-each>
        
    <xsl:if test="($containsAnyData = 'false')">
    <tr>
    <td>
    	<xsl:value-of select="$RES_NO_METRICS"/>
   	</td>    	
   	</tr>
    </xsl:if>
    <xsl:if test="($containsAnyData = 'true')">
    <tr>
    <td>                 
       <xsl:call-template name="metrics_tree"/>       
    </td>
    </tr>
    <tr>
    <td>    
    </td>
    </tr>
    </xsl:if>          
    </table>
    </xsl:if>
    </xsl:template>      
   
   <!-- =================  metrics tree ============================ -->
   
   <xsl:template name="metrics_tree">                     
      <table class="singleborder" width='100%' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
         <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
         </xsl:if>
         <tr bgcolor='{$cs_bcolor}' bordercolor='{$cs_bdrcolor}' class="details" cellspacing="0">
            <td class="singleborder" align='center' width="40%">                  
               Metric name
            </td>            
            <td class="singleborder" align='center' width="10%">                  
               Sum
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Number of items
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Mean
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Std. Deviation
            </td>
            <td class="singleborder" align='center' width="10%">                  
               Maximum
            </td>         
            <td class="singleborder" align='center' width="10%">                  
               Extreme
            </td>
         </tr>
         <tr>
            <td class="singleborder" style="padding-left:5px; padding-right:5px" colspan="7" width="100%">
               <xsl:variable name="breakMode" select="boolean(count(/ResultsSession/Metrics//Metric//Info) &gt; $breakingThreshold)"/>
               <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
                  <xsl:if test="($report_format_mode='pdf')">
                     <xsl:attribute name="pdfpadding">0</xsl:attribute>
                  </xsl:if>
                  <saxon:assign name="globalIndex" select="0"/>
                  <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
                  <xsl:if test="(@col=$red_color)">
                     <saxon:assign name="font_style" select ="'red'"/>
                  </xsl:if>

                  <xsl:for-each select="/ResultsSession/Metrics/Metric">                     
                     <li id="metrics_foldheader">
                        <table width="100%" class="details" cellpadding='0' cellspacing='0'>
                           <xsl:if test="($report_format_mode='pdf')">
                              <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
                           </xsl:if>
                           <tr>
                              <td align='left' border='0' bordercolor='{$cs_bdrcolor}' width="40%">                                 
                                 <xsl:if test="not($report_type = $email_report) and not($report_format_mode='pdf')">                     
                                    <font color="{$expand_color}">+</font>
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                 </xsl:if>                                  
                                 <xsl:if test="string-length(@col) > 0">
                                    <font class="{$font_style}"><b><xsl:value-of select="@name"/></b></font>                  
                                 </xsl:if>
                                 <xsl:if test="string-length(@col) = 0">
                                    <b><xsl:value-of select="@name"/></b>                  
                                 </xsl:if>
                                 
                              </td>
                             <xsl:call-template name="metricColumnValues">
                               <xsl:with-param name="aggType" select="@aggType"/>
                             </xsl:call-template>
                           </tr>
                        </table>
                     </li>
                     <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
                        <xsl:if test="($report_format_mode='pdf')">
                           <xsl:attribute name="pdfpadding">0</xsl:attribute>
                        </xsl:if>
                        <xsl:for-each select="./Info">
                           <xsl:call-template name="metrics_tree_node">
                              <xsl:with-param name="depth" select="1"/>
                              <xsl:with-param name="breakMode" select="$breakMode"/>
                              <xsl:with-param name="aggType" select="../@aggType"/>
                              <xsl:with-param name="canBreakHere" select="false"/>
                           </xsl:call-template>
                        </xsl:for-each>
                     </ul>
                  </xsl:for-each>
               </ul>
            </td>
         </tr>
      </table>
   </xsl:template>
   
   <!-- =================  metrics tree node ============================ -->
   
   
   <xsl:template name="metrics_tree_node">
      <xsl:param name="depth"/>
      <xsl:param name="breakMode"/>
      <xsl:param name="aggType"/>
      <xsl:param name="canBreakHere"/>
      
      <xsl:variable name="li_id" saxon:assignable="yes">metrics_foldheader</xsl:variable>
      <xsl:variable name="isExpandable" select="count(./Info)>0"/>
      <xsl:if test="not($isExpandable)">
         <saxon:assign name="li_id">item</saxon:assign>
      </xsl:if>      
      <li id="{$li_id}">
         <table width="100%" class="details" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <tr>
               <td align='left' width="40%">
                  <xsl:if test="($report_format_mode='pdf')">
                     <xsl:call-template name="make_indentation">
                        <xsl:with-param name="indentation" select="$depth * 1"/>
                     </xsl:call-template>                                    
                  </xsl:if>   
                  <xsl:if test="not($report_format_mode='pdf')">
                     <xsl:call-template name="make_indentation">
                        <xsl:with-param name="indentation" select="$depth * 4"/>
                     </xsl:call-template>
                  </xsl:if>
                  <xsl:if test="($isExpandable = 'true') and (not($report_type = $email_report)) and not($report_format_mode='pdf')">                     
                     <font color="{$expand_color}">+</font>
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                  </xsl:if>
                  <xsl:if test="not($isExpandable = 'true')">
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                     <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                  </xsl:if>
                 <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
                 <xsl:if test="(@col=$red_color)">
                    <saxon:assign name="font_style" select ="'red'"/>
                 </xsl:if>
                  
                  <xsl:if test="($depth > '0') and ($depth &lt; '3')">
                     <xsl:if test="string-length(@col) > 0">
                        <font class="{$font_style}"><b><xsl:value-of select="@elem"/></b></font>                  
                     </xsl:if>
                     <xsl:if test="string-length(@col) = 0">
                        <b><xsl:value-of select="@elem"/></b>                  
                     </xsl:if>
                  </xsl:if>
                  <xsl:if test="($depth > '2')">
                     <xsl:if test="string-length(@col) > 0">
                        <font class="{$font_style}"><xsl:value-of select="@elem"/></font>                  
                     </xsl:if>
                     <xsl:if test="string-length(@col) = 0">
                        <xsl:value-of select="@elem"/>                  
                     </xsl:if>                     
                  </xsl:if>
               </td>
              <xsl:call-template name="metricColumnValues">
                <xsl:with-param name="aggType" select="$aggType"/>
              </xsl:call-template>
            </tr>
         </table>
         <saxon:assign name="globalIndex" select="$globalIndex + 1"/>
      </li>
      <ul class="metrics" id="metrics_foldinglist" style="padding-left: 0px;">
         <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="pdfpadding">0</xsl:attribute>
         </xsl:if>
         <xsl:if test="$depth > '1' and (not($report_type = $email_report))">
            <xsl:attribute name="style">padding-left: 0px; display:none</xsl:attribute>            
         </xsl:if>
         <xsl:variable name="numberChildren" select="count(./Info)"/>                        
         <xsl:variable name="childCounter" select="0" saxon:assignable="yes"/>
         <xsl:for-each select="./Info">
            <saxon:assign name="childCounter" select="$childCounter + 1"/>  
            <xsl:call-template name="metrics_tree_node">
               <xsl:with-param name="depth" select="$depth + 1"/>
               <xsl:with-param name="breakMode" select="$breakMode"/>
               <xsl:with-param name="aggType" select="$aggType"/>
               <xsl:with-param name="canBreakHere" select="not(boolean($childCounter = $numberChildren))"/>
            </xsl:call-template>
         </xsl:for-each>
      </ul>
      <xsl:if test="($report_format_mode='pdf')">
         <xsl:if test="$canBreakHere">
            <xsl:if test="count(./Info) &gt; 0">
               <xsl:if test="$breakMode">
                  <xsl:if test="$globalIndex &gt; $breakingSize">
                     <BREAK-TABLE />
                     <saxon:assign name="globalIndex" select="0" />
                  </xsl:if>
               </xsl:if>
            </xsl:if>
         </xsl:if>
      </xsl:if>
   </xsl:template>
   
   <!-- =================  metrics column values ============================ -->
   
   <xsl:template name="metricColumnValues">
     <xsl:param name="aggType"/>     
      <xsl:variable name="font_style" saxon:assignable="yes" select="'black'"/>
      <xsl:if test="(@col=$red_color)">
           <saxon:assign name="font_style" select ="'red'"/>
      </xsl:if>
      <td align='right' width="10%">                  
         <xsl:if test="string-length(@val) > 0">
            <xsl:if test="($aggType = 'SUM')">
              <xsl:if test="string-length(@col) > 0">
                 <font class="{$font_style}"><b><xsl:value-of select="@val"/></b></font>                  
              </xsl:if>
              <xsl:if test="string-length(@col) = 0">
                 <b><xsl:value-of select="@val"/></b>                  
              </xsl:if>
            </xsl:if>
         </xsl:if>
         <xsl:if test="string-length(@val) = 0">
            <xsl:if test="string-length(@col) > 0">
               <font class="{$font_style}"><b><xsl:value-of select="@sum"/></b></font>                  
            </xsl:if>
            <xsl:if test="string-length(@col) = 0">
               <b><xsl:value-of select="@sum"/></b>                  
            </xsl:if>
         </xsl:if>
      </td>
      <td align='right' width="10%">         
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@noi"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@noi"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">        
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@avg"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@avg"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">                  
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@stddev"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@stddev"/></b>                  
         </xsl:if>
      </td>
      <td align='right' width="10%">

        <xsl:if test="string-length(@val) > 0">
          <xsl:if test="($aggType = 'MAX')">
            <xsl:if test="string-length(@col) > 0">
              <font class="{$font_style}"><b><xsl:value-of select="@val"/></b></font>
            </xsl:if>
            <xsl:if test="string-length(@col) = 0">
              <b><xsl:value-of select="@val"/></b>
            </xsl:if>
          </xsl:if>
        </xsl:if>

        <xsl:if test="string-length(@val) = 0">
          <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@max"/></b></font>                  
          </xsl:if>
          <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@max"/></b>                  
          </xsl:if>
        </xsl:if>
      </td>
      <td align='right' width="10%">
         <xsl:if test="string-length(@col) > 0">
            <font class="{$font_style}"><b><xsl:value-of select="@extr"/></b></font>                  
         </xsl:if>
         <xsl:if test="string-length(@col) = 0">
            <b><xsl:value-of select="@extr"/></b>                  
         </xsl:if>
      </td>
   </xsl:template>
        
    <!-- =================  print metric items ============================ -->
    
    <xsl:template name="metric_items">
       <xsl:param name="infosList"/>
       <xsl:param name="metrics"/>
       <xsl:param name="depth"/>
       <xsl:param name="indentation"/>  
    
       <xsl:variable name="curr_symbol" saxon:assignable="yes"/>                                                                
       <xsl:for-each select="$infosList">
          <xsl:sort select="@disp"/>
          <xsl:sort select="@elem"/>
    
          <xsl:if test="not((@elem) = ($curr_symbol))">
             <saxon:assign name="curr_symbol" select="@elem"/>           
             <xsl:variable name="infosListForSymbol" select="$infosList[@elem=($curr_symbol)]"/>
         
             <xsl:call-template name="metric_values">
			    <xsl:with-param name="infosList" select="$infosListForSymbol"/>
			    <xsl:with-param name="depth" select="$depth"/>
                <xsl:with-param name="metrics" select="$metrics"/>                
			    <xsl:with-param name="indentation" select="$indentation"/>
             </xsl:call-template>
          </xsl:if>
       
       </xsl:for-each>

    </xsl:template>
    
    <!-- =================  print metric values ============================ -->
    
    <xsl:template name="metric_values">
       <xsl:param name="infosList"/>
       <xsl:param name="depth"/>
       <xsl:param name="metrics"/>
       <xsl:param name="indentation"/>       
		
       <xsl:variable name="symbol_name" select="@elem"/>
       <tr>
          <td border='1' bordercolor='{$cs_bdrcolor}'><xsl:value-of select="($indentation)" disable-output-escaping="yes"/>
       <xsl:if test="($depth = '0')">                 
          <b><xsl:value-of select="$symbol_name"/></b>
       </xsl:if>
       <xsl:if test="($depth > '0')">                 
          <xsl:value-of select="$symbol_name"/>
       </xsl:if>
       </td>       
       
       <xsl:variable name="currMetricId" saxon:assignable="yes"/>
       <xsl:for-each select="$metrics">
  	    <xsl:variable name="aggType" select="@aggType"/>
     	  <xsl:variable name="metricId" select="@id"/>
          <xsl:variable name="value" saxon:assignable="yes"/>              
          <xsl:for-each select="$infosList">
             <saxon:assign name="currMetricId" select="results:getMetricIdForInfo($depth,.)"/>
             <xsl:if test="($currMetricId = $metricId)">
                <xsl:if test="string-length(./@val) > 0">
		           <saxon:assign name="value" select="./@val"/>
                </xsl:if>                   	 
                <xsl:if test="not(string-length(./@val) > 0)">                  
                   <xsl:if test="($aggType = 'SUM')">
	    	          <saxon:assign name="value" select="./@sum"/>
                   </xsl:if>
                   <xsl:if test="($aggType = 'MAX')">
        	          <saxon:assign name="value" select="./@max"/>
                   </xsl:if>
                </xsl:if>                                          
             </xsl:if>                
          </xsl:for-each>               
          <td align="right" border='1' bordercolor='{$cs_bdrcolor}'>
          <xsl:if test="string-length($value) > 0">
             <xsl:value-of select="($value)"/> 
          </xsl:if>
          <xsl:if test="not(string-length($value) > 0)">-</xsl:if>
          </td>
       </xsl:for-each>          
       </tr>
       
       <xsl:variable name="visibleInfosList" select="$infosList/Info[@disp]"/>
       
       <xsl:if test="count($visibleInfosList) > '0'">	        
          <xsl:call-template name="metric_items">
             <xsl:with-param name="infosList" select="$visibleInfosList"/>
             <xsl:with-param name="metrics" select="$metrics"/>
             <xsl:with-param name="depth" select="($depth + 1)"/>
             <xsl:with-param name="indentation" select="concat($indentation,$nbsp,$nbsp,$nbsp,$nbsp,$nbsp)"/>
          </xsl:call-template>       
	   </xsl:if>
	</xsl:template>
	
    <!-- =================  function: getMetricIdForInfo - extracts metric id form Info ============================ -->

    <saxon:function name="results:getMetricIdForInfo">
      <xsl:param name="depth"/>  
      <xsl:param name="info"/>
    
      <xsl:variable name="currdepth" saxon:assignable="yes"  select="$depth"/>
      <xsl:variable name="parentnode" saxon:assignable="yes" select="$info/.."/>
      <saxon:while test="$currdepth &gt; 0">
        <saxon:assign name="currdepth" select="($currdepth)-1"/>
        <saxon:assign name="parentnode" select="$parentnode/.."/>                           
      </saxon:while>
      <saxon:return select="$parentnode/@id"/>    
                    
    </saxon:function>
	
	
	
	
	
	
	
    <!--xsl:include href="res_standards.xsl" /-->
	<!-- =================  print standards menu ============================ -->
    
    <xsl:template name="display_standards_menu">
    <xsl:param name="auth"/>
    
    <xsl:variable name="href" saxon:assignable="yes">#cs</xsl:variable>
    <xsl:if test="$auth">    	
    	<saxon:assign name="href" select="concat('#cst_',$auth)"/>
    </xsl:if>
    
    <xsl:if test="($coding_standards) > 0">   
	    <xsl:call-template name="display_linked_menu_item">
	     <xsl:with-param name="text" select="$RES_PARAMETER_CODING_STANDARDS" />
	     <xsl:with-param name="link" select="$href" />
	    </xsl:call-template>
    </xsl:if>
    </xsl:template>

    <!-- =================  print standards ============================ -->
    
    <xsl:template name="display_standards">
    <!-- print coding standards header -->
    <xsl:if test="($coding_standards) > 0">
    <br/>
    <xsl:call-template name="cs_header"/>
    </xsl:if>
    
    <!-- print coding standards summary -->
    <xsl:if test="($coding_standards) > 0">
    <xsl:if test="($generate_graphs = 'true') and ($cs_history) > 0">
    <br/>
    <xsl:call-template name="generate_graph">
       <xsl:with-param name="graph" select="/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]"/>
       <xsl:with-param name="img_name" select="concat('standard_',$org_time)"/>
    </xsl:call-template>
    </xsl:if>
    <br/>
            <xsl:if test="($report_format_mode='text')">
                <xsl:call-template name="cs_summary_text"/>
            </xsl:if>
            <xsl:if test="not($report_format_mode='text')">
                <xsl:call-template name="cs_summary"/>
            </xsl:if>
            
            
            <!-- coding standards summary -->
            
            <xsl:if test="($cs_rules) > 0 and ($cs_errors_nmb) > 0">
                <br/>
                <xsl:call-template name="cs_error_summary"/>
            </xsl:if>
            
            <br/>
            
        	<xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
            
            <xsl:if test="($authors_details) = 'true'">
                
                <xsl:if test="($cs_errors_nmb) > 0 or ($cs_supp_errors_nmb) > 0">
                    <xsl:call-template name="cs_authors_summary"/>
                </xsl:if>
                
                <!-- print coding standards error details for each auth -->
                <xsl:if test="($dev_errors) = 'true'">
                    <br/>
                    <table width='{$width}' border='0' bordercolor='#999999' cellpadding='0' cellspacing='0'>
                        <xsl:if test="($report_format_mode='pdf')">
                            <xsl:attribute name="cols">7% 63% 30%</xsl:attribute>
                        </xsl:if>                
                        <xsl:call-template name="summary"/>
                    </table>
                </xsl:if>
            </xsl:if>
            
            <xsl:if test="($contexts_details) = 'true'">
                <xsl:if test="not(($dev_errors) = 'true')"><br/></xsl:if>
                <xsl:call-template name="standards_tested_files_details"/>        
            </xsl:if>
            
            <xsl:if test="($dev_errors) = 'true'">
                <xsl:if test="($authors_details) = 'true' or ($contexts_details) = 'true'">
                    <br/>
                    <xsl:call-template name="bd_draw_manager_legend"/>
                </xsl:if>
            </xsl:if>
            
            <!-- coding standards active rules list -->
            <xsl:if test="($show_active_rules) = 'true'">
                <xsl:call-template name="cs_active_rules"/>
            </xsl:if>
        </xsl:if>
	</xsl:if>
    </xsl:template>    
        
    <!-- =================  print standards author details ============================ -->
    
    <xsl:template name="standards_author_details_info">
        <xsl:param name="auth"/>
        <xsl:param name="authid"/>        
        <xsl:param name="authidx"/>
        <xsl:param name="author_cs_errors"/>
        <xsl:param name="author_urgent_cs_errors"/>
        <xsl:param name="author_cs_suppr_msgs"/>
        
        <xsl:variable name="author_cs_history" select="count(/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author[@name = $auth]/X)"/>
    
    <!-- standard history graph -->
    <xsl:if test="($generate_graphs = 'true') and ($author_cs_history) > 0">
       <xsl:call-template name="generate_graph">
          <xsl:with-param name="graph" select="/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]"/>
          <xsl:with-param name="img_name" select="concat('standard_',$authid,'_',$org_time)"/>
          <xsl:with-param name="auth" select="$auth"/>
       </xsl:call-template>
       <br/>
    </xsl:if>
    
    
    
    <!-- cs summary info -->
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <!-- recommended .... -->
    <xsl:if test="$show_recommended > 0">
	    <tr>
	    <td align="left">
	    <xsl:if test="($author_urgent_cs_errors) > 0">
	        <a class="black_link" href="#cs_urg_{$authid}"><b><xsl:value-of select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH"/></b></a>:
	    </xsl:if>
	    <xsl:if test="not(($author_urgent_cs_errors) > 0)">
	        <b><xsl:value-of select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH"/></b>:
	    </xsl:if>
	    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	    <xsl:value-of select="($author_urgent_cs_errors)"/>
	    </td>
	    </tr>
	    <!-- push .... -->
	    <tr>
	    <td align="left">
	    <xsl:call-template name="import_errs"/>
	    </td>
	    </tr>
    </xsl:if>
    <!-- tasks -->
    <tr>
    <td align="left">
        <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>:
    <!-- total tasks -->    
    <xsl:value-of select="($author_cs_errors)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="($report_type=$email_report) or ($author_cs_errors = $author_urgent_cs_errors)">
        <b><xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/></b>,
    </xsl:if>   
    <xsl:if test="($author_cs_errors > $author_urgent_cs_errors) and not($report_type=$email_report)">
        <a class="black_link" href="#cs_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/></b></a>,
    </xsl:if>   
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>

    <!-- delta total -->
    <xsl:if test="count(/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author) > 0">
    <xsl:call-template name="format_author_total_delta">
        <xsl:with-param name="delta" select="/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author[@name=($auth)]/Delta"/>
    </xsl:call-template>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <b><xsl:value-of select="$RES_PARAMETER_DELTA_TOTAL"/></b>,
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>

    <!-- supp -->   
    <xsl:value-of select="($author_cs_suppr_msgs)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="not($report_type=$email_report) and ($suppr_msgs = 'true') and (($author_cs_suppr_msgs) > 0)">
        <a class="black_link" href="#css_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_SUPPRESSED"/></b></a>
    </xsl:if>
    <xsl:if test="($report_type=$email_report) or not($suppr_msgs = 'true') or not(($author_cs_suppr_msgs) > 0)">
        <b><xsl:value-of select="$RES_PARAMETER_SUPPRESSED"/></b>
    </xsl:if>
    </td>
    </tr>

    <xsl:if test="($show_recommended > 0)">
       <xsl:variable name="old_goals" select="count(/ResultsSession/CodingStandards/Goal)"/>
       <tr>
       <td align="left">
          <b><xsl:value-of select="$RES_PARAMETER_GOAL"/></b>:
          <xsl:if test="$old_goals > 0">
            <xsl:call-template name="print_standards_goals_data"/>
          </xsl:if>
          <xsl:if test="$goals > 0">
            <xsl:call-template name="print_goals">
                <xsl:with-param name="violationsList" select="/ResultsSession/CodingStandards/StdViols/*[@auth=($auth)]"/>
            </xsl:call-template>
          </xsl:if>
       </td>
       </tr>
    </xsl:if>
    </table>
    <br/>
    
    
    <xsl:if test="($coding_standards > 0)">
        <!-- recommended tasks -->
        <xsl:if test="$show_recommended > 0 and ($author_urgent_cs_errors > 0)">
	        <xsl:call-template name="cs_error_author_summary">
	        <xsl:with-param name="auth" select="($auth)"/>
	        <xsl:with-param name="authidx" select="($authidx)"/>
	        <xsl:with-param name="urgent">true</xsl:with-param>
	        </xsl:call-template>
		    <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
		        <br/>
		        <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
		        <xsl:if test="($report_format_mode='pdf')">
		          <xsl:attribute name="cols">7% 63% 30%</xsl:attribute>
		        </xsl:if>     
	            <xsl:call-template name="summary_details">
	            <xsl:with-param name="auth" select="($auth)"/>
	            <xsl:with-param name="authid" select="($authid)"/>
	            <xsl:with-param name="mode">single</xsl:with-param>
	            <xsl:with-param name="urgent">true</xsl:with-param>
	            </xsl:call-template>
		        </table>
		     </xsl:if>
        </xsl:if>
        
	    <!-- all tasks -->
	    <xsl:if test="not($show_recommended > 0) or (($author_cs_errors > $author_urgent_cs_errors) and not($report_type = $email_report))">
		    <xsl:call-template name="cs_error_author_summary">
		    <xsl:with-param name="auth" select="($auth)"/>
		    <xsl:with-param name="authidx" select="($authidx)"/>
		    </xsl:call-template>
		    <br/>
		</xsl:if>
	    <xsl:if test="not($show_recommended > 0) or (($author_cs_errors > $author_urgent_cs_errors) and not($report_type = $email_report)) or (not($author_urgent_cs_errors > 0) and ($suppr_msgs = 'true') and ($author_cs_suppr_msgs) > 0)">
	      <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
	      <xsl:if test="($report_format_mode='pdf')">
	          <xsl:attribute name="cols">7% 63% 30%</xsl:attribute>
	      </xsl:if>     
	      <xsl:call-template name="summary_details">
	      <xsl:with-param name="auth" select="($auth)"/>
	      <xsl:with-param name="authid" select="($authid)"/>
	      <xsl:with-param name="mode">single</xsl:with-param>
	      </xsl:call-template>
	      </table>
	    </xsl:if>
	    <xsl:call-template name='bd_draw_developer_legend'>
	    <xsl:with-param name='auth' select="$auth"/>
	    <xsl:with-param name='param_urgent'><xsl:if test="$report_type=$email_report">true</xsl:if></xsl:with-param>
	    </xsl:call-template>
	</xsl:if>
    </xsl:template>
    
    <!-- =================  print coding standards goals data ============================ -->

    <xsl:template name="print_standards_goals_data">

    <xsl:variable name="goal_desc" saxon:assignable="yes"></xsl:variable>
   
    <!-- DON'T PERFORM TASKS -->
    <xsl:if test="($cs_goal_mode) = '0'">
        <saxon:assign name="goal_desc"> <xsl:value-of select="$RES_PARAMETER_DONT_PERFORM_TASKS"/> </saxon:assign>    
    </xsl:if>
    <!-- ALL TASKS -->
    <xsl:if test="($cs_goal_mode) = '1'">
        <saxon:assign name="goal_desc"> <xsl:value-of select="$RES_PARAMETER_ACCOMPLISH_ALL_TASKS"/> </saxon:assign>
    </xsl:if>    
    <!-- SUGGEST TASKS -->
      <xsl:if test="($cs_goal_mode) = '2'">
       <xsl:if test="not($cs_goal_happy = '0')">
       <saxon:assign name="goal_desc" select="concat($goal_desc,$RES_PARAMETER_GOAL_NO_MORE_THAN,' &lt;b&gt;',$cs_goal_happy,'&lt;/b&gt; ',$RES_PARAMETER_GOAL_CS_VIOLATIONS)"/>
       </xsl:if>
       <xsl:if test="$cs_goal_happy = '0'">
       <saxon:assign name="goal_desc" select="concat($RES_PARAMETER_GOAL_NO,' ',$RES_PARAMETER_GOAL_CS_VIOLATIONS)"/>
       </xsl:if>
       <xsl:if test="not($cs_goal_happy_only = 'true') and string-length($cs_goal_date) > 0">
       <saxon:assign name="goal_desc" select="concat($goal_desc,' ',$RES_PARAMETER_GOAL_BY,' &lt;b&gt;',$cs_goal_date,'&lt;/b&gt;')"/>
      </xsl:if>
    </xsl:if>
    
    <xsl:if test="not(string-length($goal_desc) > 0)">
        <saxon:assign name="goal_desc"> <xsl:value-of select="$RES_PARAMETER_ACCOMPLISH_ALL_TASKS"/> </saxon:assign>
    </xsl:if>
    <xsl:value-of select="($goal_desc)" disable-output-escaping="yes"/>
    
    </xsl:template>
        
    <!-- =================  print coding standards header ============================ -->
    
    <xsl:template name="cs_header">
    <xsl:param name="ref"/>
    <xsl:if test="not(string-length($ref) > 0)">
    <a name="cs"/>
    </xsl:if>
    <xsl:if test="string-length($ref) > 0">
    <a name="{$ref}"/>
    </xsl:if>
    <table class="header" width="{$width}" border="0" bordercolor="{$cs_bdrcolor}" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
        </xsl:if>
        <tr>
           <td width="15%"></td>
           <td align="center">
              <div class="header"><xsl:value-of select="$RES_PARAMETER_CODING_STANDARDS"/></div>
           </td>
           <td width="15%" align="right" valign="bottom">
	  	      <xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
                 <xsl:call-template name="back_to_top"/>
              </xsl:if>
   		      <saxon:assign name="first_back_to_top">false</saxon:assign>
           </td>
        </tr>
    </table>
    </xsl:template>
    
    <!-- =================  cs_summary_title ============================ -->
    
    <xsl:template name="cs_summary_title">
    <xsl:param name="urgent"/>
    <xsl:variable name="sort_cat" select="concat('javascript:sortByCategory(',$urgent,')')"/>   
    <xsl:variable name="sort_sev" select="concat('javascript:sortBySeverity(',$urgent,')')"/>
    <xsl:variable name="sort_cat_link" select="concat('cs_link_cat',$urgent)"/>     
    <xsl:variable name="sort_sev_link" select="concat('cs_link_sev',$urgent)"/>     
    <tr>
    <td>
    
    <table class="header" width="100%" border="0" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
        
        <tr>        
        <xsl:if test="not(($report_type) = ($email_report)) and ($report_format_mode='html')">
        <td width="30%"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
        </xsl:if>
        
        <td align="center">
            <xsl:if test="not($urgent = 'true')">
                <xsl:if test="($report_format_mode='pdf')">
                <div class="small_header" id="cs_title_cat" style="display:block;">
                    <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_TOTAL"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_CATEGORY"/>
                </div>
                </xsl:if>        
                <xsl:if test="$report_format_mode='html'">
                    <div class="small_header" id="cs_title_cat" style="display:block;">    
                        <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_TOTAL"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_CATEGORY"/>
                    </div><div class="small_header" id="cs_title_sev" style="display:none;">    
                        <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_TOTAL"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_SEVERITY"/>
                    </div>
                </xsl:if>
            </xsl:if>
            <xsl:if test="($urgent = 'true')">
                <xsl:if test="($report_format_mode='pdf')">
               	<div class="small_header" id="cs_title_cat" style="display:block;">
                    <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_RECOMMENDED"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_CATEGORY"/>
                </div>
                </xsl:if>
                <xsl:if test="$report_format_mode='html'">
                    <div class="small_header" id="cs_title_cattrue" style="display:block;">    
                        <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_RECOMMENDED"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_CATEGORY"/>
                    </div><div class="small_header" id="cs_title_sevtrue" style="display:none;">    
                       <xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_RECOMMENDED"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_BY_SEVERITY"/>
                    </div>
                </xsl:if>
            </xsl:if>
        </td>

        <xsl:if test="not(($report_type) = ($email_report)) and ($report_format_mode='html')">
        
        <td align="right" width="30%"><font class="gray2"><xsl:value-of select="$RES_PARAMETER_BY"/></font>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       
            <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="($sort_cat)"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_CATEGORY"/></xsl:with-param>
                <xsl:with-param name="class">gray_red_link</xsl:with-param>
                <xsl:with-param name="id" select="($sort_cat_link)"/>
                <xsl:with-param name="email_class">red2</xsl:with-param>
            </xsl:call-template>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="($sort_sev)"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_SEVERITY"/></xsl:with-param>
                <xsl:with-param name="class">gray_red_link</xsl:with-param>
                <xsl:with-param name="id" select="($sort_sev_link)"/>
                <xsl:with-param name="email_class">gray_red</xsl:with-param>
            </xsl:call-template>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        </td>    
        </xsl:if>
        </tr>
    </table>
    </td>
    </tr>
    </xsl:template> 
    
    <!-- =================  print coding standards auth info ============================ -->
    
    <xsl:template name="cs_author_info">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>

    <xsl:variable name="author_cs_violations" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
    <xsl:variable name="author_exec_violations" 
        select="count(/ResultsSession/Exec/ExecViols/ExecViol[@auth=($auth)])"/>
    <xsl:variable name="author_tcases" 
        select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)"/>
    <xsl:variable name="author_recommended_errors" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true') and @urgent='true'])"/>
    <xsl:variable name="author_cs_supp" 
        select="sum(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)]/@suppCount)"/>
    <xsl:variable name="enable_supp" saxon:assignable="yes">0</xsl:variable>
    <xsl:if test="($suppr_msgs = 'true') and (($author_cs_supp) > 0)">
    <saxon:assign name="enable_supp">1</saxon:assign>
    </xsl:if>    
    <xsl:variable name="author_all_tasks" select="($author_cs_violations) + ($author_tcases) + ($author_exec_violations) + ($enable_supp)"/>    
     
    <!--
    <option value="#cs_{$auth}"><xsl:value-of select="($auth)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    [<xsl:value-of select="($author_cs_violations)"/>]</option>
    -->
    <tr>
    <td class="singleborder" align="left">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <xsl:call-template name="standards_author_link">
          <xsl:with-param name="auth" select="($auth)"/>
          <xsl:with-param name="authid" select="($authid)"/>
          <xsl:with-param name="hasAuthorRecommendedTasks" select="boolean($author_recommended_errors > 0)"/>
          <xsl:with-param name="hasAuthorTasks" select="boolean($author_all_tasks > 0)"/>
       </xsl:call-template>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($author_cs_supp)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    <xsl:if test="count(/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author) > 0">
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    
    <xsl:call-template name="format_author_total_delta">
        <xsl:with-param name="delta" select="/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author[@name=($auth)]/Delta"/>
    </xsl:call-template>
    
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    </xsl:if>
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($author_cs_violations)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    <xsl:if test="$show_recommended > 0">
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($author_recommended_errors)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    </xsl:if>
    </tr>
    <!-- TODO remove? /xsl:if -->
    </xsl:template> 
    
    <!-- =================  print coding standards auth list ============================ -->
    
    <xsl:template name="cs_author_list">
        <xsl:for-each select="/ResultsSession/Authors/Author">        
            <xsl:call-template name="cs_author_info">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
            </xsl:call-template>
            
       </xsl:for-each> 
    </xsl:template>     
    
    <!-- =================  cs_authors_summary ============================ -->
    
    <xsl:template name="cs_authors_summary">
    
    <xsl:variable name="author_cs_history" select="count(/ResultsSession/CodingStandards/History/Graph[@id=$checkedlines_graph_id]/Authors/Author)"/>
    
    <xsl:call-template name="authors_header"/>    
    
    <table align="center" class="singleborder" width='{$authors_width}' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
        
        <xsl:if test="$author_cs_history > 0">
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:if test="$show_recommended > 0">
                    <xsl:attribute name="cols">52% 12% 12% 12% 12%</xsl:attribute>
                </xsl:if>
                <xsl:if test="$show_recommended = 0">
                    <xsl:attribute name="cols">50% 17% 17% 16%</xsl:attribute>
                </xsl:if>
            </xsl:if>
        </xsl:if>
        <xsl:if test="$author_cs_history = 0">
            <xsl:if test="($report_format_mode='pdf')">
                 <xsl:if test="$show_recommended > 0">
                 <xsl:attribute name="cols">50% 17% 17% 16%</xsl:attribute>
                </xsl:if>
                <xsl:if test="$show_recommended = 0">
                 <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
                </xsl:if>
            </xsl:if>
        </xsl:if>
    <tr bgcolor="{$cs_bcolor}">
    <td class="singleborder" width="50%" align="center" rowspan="2">
        <b><xsl:value-of select="$RES_PARAMETER_AUTHOR"/></b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <xsl:if test="$author_cs_history = 0">
    	<xsl:if test="$show_recommended > 0">
            <td class="singleborder" colspan="3" align='center'>
            <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>                    
            </td>      
        </xsl:if>
        <xsl:if test="$show_recommended = 0">
            <td class="singleborder" colspan="2" align='center'>
            <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>                    
            </td> 
        </xsl:if>              
    </xsl:if>
    <xsl:if test="$author_cs_history > 0">
    	<xsl:if test="$show_recommended > 0">
            <td class="singleborder" colspan="4" align='center'>
                <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
            </td>       
        </xsl:if>
        <xsl:if test="$show_recommended = 0">
            <td class="singleborder" colspan="3" align='center'>
                <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
            </td>   
        </xsl:if>     
    </xsl:if>
    </tr>
        <tr bgcolor="{$cs_bcolor}">
            
            <td class="singleborder" align="center">
                <xsl:value-of select="$RES_PARAMETER_SUPPRESSED"/>
            </td>
            <xsl:if test="$author_cs_history > 0">
                <td class="singleborder" align="center">
                    <xsl:value-of select="$RES_PARAMETER_DELTA_TOTAL"/>
                </td>
            </xsl:if>
            <td class="singleborder" align="center">
                <xsl:value-of select="$RES_PARAMETER_TOTAL"/>
            </td>                       
            <xsl:if test="$show_recommended > 0">
                <td class="singleborder" align="center">
                    <xsl:value-of select="$RES_PARAMETER_RECOMMENDED"/>
                </td>
            </xsl:if>
        </tr>
    <xsl:call-template name="cs_author_list"/>
    </table>
    </xsl:template> 
    
    <!-- =================  print details of errors ============================ -->
    
    <xsl:template name="summary_details">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="mode"/>
    <xsl:param name="urgent"/>

    <xsl:call-template name="summary_details_by_file">
    <xsl:with-param name="auth"  select="$auth"/>
    <xsl:with-param name="authid"  select="$authid"/>
    <xsl:with-param name="mode"  select="$mode"/>
    <xsl:with-param name="urgent"  select="$urgent"/>
    </xsl:call-template>
    </xsl:template> 
    
    <!-- =================  print summary ============================ -->
    
    <xsl:template name="summary">
        <xsl:for-each select="/ResultsSession/Authors/Author">
        
            <xsl:call-template name="summary_details">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
                <xsl:with-param name="mode">summary</xsl:with-param>
            </xsl:call-template>

       </xsl:for-each> 
    </xsl:template>         
	    
    <!-- =================  summary_details_by_file ============================ -->
    
    <xsl:template name="summary_details_by_file">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="mode"/>
    <xsl:param name="urgent"/>
    
    <xsl:variable name="totErrs" select="tmp" saxon:assignable="yes"/>
    <xsl:if test="not(($urgent) = 'true')">
    <saxon:assign name="totErrs" select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
    </xsl:if>
    <xsl:if test="($urgent) = 'true'">
    <saxon:assign name="totErrs" select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true') and @urgent='true'])"/>
    </xsl:if>
    <!--xsl:variable name="supp_msgs"
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/-->
    <xsl:variable name="supp_msgs"
        select="count(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)])"/>

    <xsl:if test="($totErrs > 0)">
	<xsl:variable name="anchor" saxon:assignable="yes" select="concat('cs_urg_',$authid)"/>
   	<xsl:variable name="message" select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH" saxon:assignable="yes"/>    		    	
    <xsl:if test="not(($urgent) = 'true')">
    	<saxon:assign name="anchor" select="concat('cs_',$authid)"/>
    	<saxon:assign name="message" select="$RES_PARAMETER_TOTAL_TASKS"/>
    </xsl:if>
    <tr>     				   
    	<xsl:call-template name="details_table_auth_header">
    		<xsl:with-param name="auth" select="$auth"/>
    		<xsl:with-param name="anchor" select="$anchor"/>
    		<xsl:with-param name="number" select="$totErrs"/>
    		<xsl:with-param name="message" select="$message"/>    		    		
   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
    </tr>
    <tr>
    <td colspan="3" align="left">
    <table width="100%" bgcolor="#FFFFFF" bordercolor='{$cs_bdrcolor}' class="doubleborder" border="0" cellpadding="0" cellspacing="0">
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">1% 5% 64% 30%</xsl:attribute>
    </xsl:if> 
    
    <xsl:variable name="tmp_file_name" select="empty" saxon:assignable="yes"/>    
    <xsl:for-each select="/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')]">
    <xsl:variable name="fileName" select="@resFile" saxon:assignable="yes"/>    
    
    <xsl:if test="string-length(@locFile) > 0">
        <saxon:assign name="fileName" select="@locFile"/>
    </xsl:if>     
    <xsl:if test="string-length(@uri) > 0">
        <saxon:assign name="fileName" select="@uri"/>
    </xsl:if>     
    
    <xsl:variable name="urgent_err" select="@urgent"/>
    <xsl:variable name="rule" select="@rule"/>
    <xsl:variable name="sev" select="@sev"/>

    <xsl:if test="($urgent = 'true' and $urgent_err = 'true') or not($urgent = 'true')">
    
        <xsl:if test="not($tmp_file_name = $fileName)">            
	<tr>
    <td style="padding-right:10px;padding-left:10px" colspan="3">
    <b><xsl:value-of select="($fileName)"/></b>
    </td>
    </tr>
    </xsl:if>
    <xsl:variable name="violationID" saxon:assignable="yes"/>
    <saxon:assign name="violationID">
        <xsl:text>authViolFAid</xsl:text>
        <xsl:value-of select="$globalIndex"/>
        <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
    </saxon:assign>
    <tr>
    <xsl:if test="((local-name()='FlowViol') or (local-name()='DupViol')) and not(($report_type) = ($email_report))">
        <xsl:attribute name="id"><xsl:value-of select="($violationID)"/>H</xsl:attribute>
        <xsl:attribute name="style">cursor:pointer</xsl:attribute>
        <xsl:attribute name="onclick">javascript:expandViolation(&#39;<xsl:value-of select="($violationID)"/>H&#39;,&#39;<xsl:value-of select="($violationID)"/>&#39;, &#39;0&#39;)</xsl:attribute>
    </xsl:if>
    <td width="1%" align="right" style="padding-left:10px">
        <xsl:if test="(local-name()='FlowViol' or local-name()='DupViol') and not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <font class="{$expand_color}"><span>+</span></font>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        </xsl:if>
    </td>
    <td width="2%" align="right">
    <xsl:variable name="ln" select="@ln"/>
    <xsl:if test="not($ln = '-1')"> 
        <font class="gray"><xsl:value-of select="($ln)"/>:<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></font>
    </xsl:if>
    </td>
    <td>
    <xsl:value-of select="@msg"/>
    <xsl:variable name="rev" select="@rev"/>
    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="($rev)"/></font>
    </xsl:if>
    </td>
    <td style="padding-right:10px;" align="right">
       <xsl:call-template name="standards_rule_link">
          <xsl:with-param name="rule" select="($rule)"/>
          <xsl:with-param name="sev" select="($sev)"/>
       </xsl:call-template>
    </td>
    </tr>
    <xsl:if test="(local-name()='DupViol' and @tool='c++test')">
      <xsl:call-template name="dup_path">
        <xsl:with-param name="checkedFilesStyle">false</xsl:with-param>
        <xsl:with-param name="violationID" select="$violationID"/>
      </xsl:call-template>
    </xsl:if>

    <xsl:if test="local-name()='FlowViol'">        
       <xsl:variable name="position" saxon:assignable="yes"></xsl:variable>       
       <xsl:call-template name="bd_dump_path">
          <xsl:with-param name="identifier" select="$violationID"/>
          <xsl:with-param name="checkedFilesStyle">false</xsl:with-param>        
       </xsl:call-template>

    </xsl:if>
            
    <saxon:assign name="tmp_file_name" select="$fileName"/>
    
    </xsl:if>   

    </xsl:for-each>
    </table>
    </td>
    </tr>
    </xsl:if>
    <xsl:if test="($totErrs > 0)">
    <tr>
    <td colspan="3"><br/></td>
    </tr>
    </xsl:if>

    </xsl:template> 
        
    <!-- =================  print auth coding standards summary errors ============================ -->
    
    <xsl:template name="cs_error_author_summary">
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="cs_summary_title">
    <xsl:with-param name="urgent" select="($urgent)"/>
    </xsl:call-template>
    <tr>    
    <td align="left">
    
    <xsl:variable name="id_cat" select="concat('cs_cat', $urgent)"/>    
    <div id="{$id_cat}" style="display:block;">
    <table class="doubleborder" width='100%' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:variable name="catList" select="/ResultsSession/CodingStandards/Rules/CategoriesList//Category"/>
    <xsl:for-each select="$catList">
    <xsl:call-template name="cstandard">
    <xsl:with-param name="cat" select="@name"/>
    <xsl:with-param name="desc" select="@desc"/>
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authidx" select="($authidx)"/>
    <xsl:with-param name="urgent" select="($urgent)"/>
    </xsl:call-template>
    </xsl:for-each>
    </table>
    </div>
    <xsl:if test="not($report_format_mode='pdf')">
	    <xsl:variable name="id_sev" select="concat('cs_sev', $urgent)"/>    
	    <div id="{$id_sev}" style="display:none;">
	    <table width='100%' class="doubleborder" bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
	        <xsl:if test="($report_format_mode='pdf')">
	            <xsl:attribute name="cols">100%</xsl:attribute>
	        </xsl:if>
	    <xsl:call-template name="cstandard_sev">
	    <xsl:with-param name="sev">1</xsl:with-param>
	    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_1"/></xsl:with-param>
	    <xsl:with-param name="auth" select="($auth)"/>
	    <xsl:with-param name="authidx" select="($authidx)"/>
	    <xsl:with-param name="urgent" select="($urgent)"/>
	    </xsl:call-template>
	    <xsl:call-template name="cstandard_sev">
	    <xsl:with-param name="sev">2</xsl:with-param>
	    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_2"/></xsl:with-param>
	    <xsl:with-param name="auth" select="($auth)"/>
	    <xsl:with-param name="authidx" select="($authidx)"/>
	    <xsl:with-param name="urgent" select="($urgent)"/>
	    </xsl:call-template>
	    <xsl:call-template name="cstandard_sev">
	    <xsl:with-param name="sev">3</xsl:with-param>
	    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_3"/></xsl:with-param>
	    <xsl:with-param name="auth" select="($auth)"/>
	    <xsl:with-param name="authidx" select="($authidx)"/>
	    <xsl:with-param name="urgent" select="($urgent)"/>
	    </xsl:call-template>
	    <xsl:call-template name="cstandard_sev">
	    <xsl:with-param name="sev">4</xsl:with-param>
	    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_4"/></xsl:with-param>
	    <xsl:with-param name="auth" select="($auth)"/>
	    <xsl:with-param name="authidx" select="($authidx)"/>
	    <xsl:with-param name="urgent" select="($urgent)"/>
	    </xsl:call-template>
	    <xsl:call-template name="cstandard_sev">
	    <xsl:with-param name="sev">5</xsl:with-param>
	    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_5"/></xsl:with-param>
	    <xsl:with-param name="auth" select="($auth)"/>
	    <xsl:with-param name="authidx" select="($authidx)"/>
	    <xsl:with-param name="urgent" select="($urgent)"/>
	    </xsl:call-template>
	    </table>
	    </div>
    </xsl:if>
    </td></tr>
    </table>
    </xsl:template>
    
    <!-- =================  print coding standards summary errors ============================ -->
    
    <xsl:template name="cs_summary">
        <table width="{$width}" border="0" bordercolor="{$cs_bdrcolor}" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">100%</xsl:attribute>
            </xsl:if>
            <tr>
                <td width="80%">
                    <table width="100%" class="singleborder" border="0" bordercolor="{$cs_bdrcolor}" cellpadding="0" cellspacing="0">
                        <xsl:if test="($report_format_mode='pdf')">
                            <xsl:if test="($process_quick_fixes = 'true')">
                                <xsl:attribute name="cols">36% 8% 8% 8% 8% 8% 8% 8% 8%</xsl:attribute>
                            </xsl:if>
                            <xsl:if test="not($process_quick_fixes = 'true')">
                                <xsl:attribute name="cols">37% 9% 9% 9% 9% 9% 9% 9%</xsl:attribute>
                            </xsl:if>
                            
                        </xsl:if>
                        <tr>
                            <td class="singleborder" width="40%" align="center" bgcolor="{$cs_bcolor}" rowspan="2">
                                <b><xsl:value-of select="$RES_PARAMETER_PROJECT_NAME"/></b>
                                <br/>
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            </td>
                            
                            <xsl:if test="($process_quick_fixes = 'true')">
                                <td class="singleborder" align="center" bgcolor="{$cs_bcolor}" colspan="4">
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>                                
                                </td>
                            </xsl:if>
                            <xsl:if test="not($process_quick_fixes = 'true')">
                                <td class="singleborder" align="center" bgcolor="{$cs_bcolor}" colspan="3">
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>                                
                                </td>
                            </xsl:if>
                                                        
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}" colspan="2">
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <b><xsl:value-of select="$RES_PARAMETER_FILES"/></b>
                            </td>                                
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}" colspan="2">
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <b><xsl:value-of select="$RES_PARAMETER_LINES"/></b>
                            </td>                                
                        </tr>
                        <tr>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_SUPP"/>
                            </td>
                            <xsl:if test="($process_quick_fixes = 'true')">
                                <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                    <xsl:value-of select="$RES_PARAMETER_QFIX"/>
                                </td>
                            </xsl:if>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/>
                            </td>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_PER"/>
                            </td>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_CHECKED"/>
                            </td>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/>
                            </td>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_CHECKED"/>
                            </td>
                            <td class="singleborder" align="center" bgcolor="{$cs_bcolor}">
                                <xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/>
                            </td>
                        </tr>
                        <xsl:variable name="total_time" select="/ResultsSession/CodingStandards/@time"/>
                        <xsl:variable name="tchecked_lines" saxon:assignable="yes">0</xsl:variable>
                        <xsl:variable name="ttotLns" saxon:assignable="yes">0</xsl:variable>
                        <xsl:variable name="tchecked_files" saxon:assignable="yes">0</xsl:variable>
                        <xsl:variable name="ttotFiles" saxon:assignable="yes">0</xsl:variable>
                        <xsl:for-each select="/ResultsSession/CodingStandards/Projects/Project">
                            <xsl:variable name="project_name" select="@name"/>
                            <tr>
                                <!-- project -->
                                <td class="singleborder" align="left">
                                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    <xsl:value-of select="($project_name)"/>
                                </td>
                                <xsl:variable name="totErrs" select="@totErrs"/>
                                <xsl:variable name="qfixErrs" select="@qfixErrs"/>
                                <!-- errors -->                                
                                            <td class="singleborder" align="right" >
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="@suppErrs"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>
                                            
                                            <xsl:if test="($process_quick_fixes = 'true')">
                                            <td class="singleborder" align="right" >
                                                <xsl:value-of select="@qfixErrs"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>
                                            
                                            </xsl:if>
                                            <td class="singleborder" align="right" >
                                                <xsl:value-of select="$totErrs"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>
                                            
                                            <xsl:variable name="checkedLns" select="@checkedLns"/>
                                            <xsl:variable name="errs" saxon:assignable="yes">0</xsl:variable>
                                            <xsl:if test="($checkedLns) > 0">
                                                <saxon:assign name="errs" select="floor((10000 * $totErrs) div $checkedLns)"/>
                                            </xsl:if>
                                            <td class="singleborder" align="right" >
                                                <xsl:value-of select="$errs"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>
                                <!-- files -->
                                <xsl:variable name="cchecked_files" select="@checkedFiles"/>
                                <xsl:variable name="ctotFiles" select="@totFiles"/>
                                <saxon:assign name="tchecked_files" select="$tchecked_files + $cchecked_files"/>
                                <saxon:assign name="ttotFiles" select="$ttotFiles + $ctotFiles"/>

                                    
                                            <td class="singleborder" align="right">
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($cchecked_files)"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>                                            
                                            <td class="singleborder" align="right">
                                                <xsl:value-of select="($ctotFiles)"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>

                                <!-- lines -->
                                <xsl:variable name="cchecked_lines" select="@checkedLns"/>
                                <xsl:variable name="ctotLns" select="@totLns"/>
                                <saxon:assign name="tchecked_lines" select="$tchecked_lines + $cchecked_lines"/>
                                <saxon:assign name="ttotLns" select="$ttotLns + $ctotLns"/>

                                            <td class="singleborder" align="right">
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($cchecked_lines)"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>                                            
                                            <td class="singleborder" align="right">
                                                <xsl:value-of select="($ctotLns)"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>

                            </tr>
                        </xsl:for-each>
                        <tr>
                            <!-- total time, problem -->
                            <td class="singleborder" align="left">
                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                <b><xsl:value-of select="$RES_PARAMETER_TOTAL"/></b> [<xsl:value-of select="($total_time)"/>]
                            </td>
                            <!-- total errors -->

                                    <xsl:if test="not(($cs_projects_nmb) > 0)">
                                                                                       
                                            <td class="singleborder" align="right" >
                                                <b>0</b>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>                                            
                                            <td class="singleborder" align="right" >
                                                <b>0</b>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>                                            
                                            <td class="singleborder" align="right" >
                                                <b>0</b>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            </td>

                                    </xsl:if>
                                    <xsl:if test="($cs_projects_nmb) > 0">

                                            <xsl:call-template name="totErrs"/>

                                    </xsl:if>

                            <!-- checked / total files -->

                                        <td class="singleborder" align="right">
                                            <b>
                                                <xsl:value-of select="($tchecked_files)"/>
                                            </b>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        </td>
                                        <td class="singleborder" align="right">
                                            <b>
                                                <xsl:value-of select="($ttotFiles)"/>
                                            </b>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        </td>

                            <!-- checked / total lines -->

                                        <td class="singleborder" align="right">
                                            <b>
                                                <xsl:value-of select="($tchecked_lines)"/>
                                            </b>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        </td>
                                        <td class="singleborder" align="right">
                                            <b>
                                                <xsl:value-of select="($ttotLns)"/>
                                            </b>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        </td>

                        </tr>
                    </table>
                </td>
            </tr>
        </table>
    </xsl:template>
    
    <!-- =================  print coding standards summary errors - text mode ============================ -->
    
    <xsl:template name="cs_summary_text">
        <table>                        
            <tr>
                <td>
                    <xsl:value-of select="$RES_PARAMETER_PROJECT_NAME"/>                                
                </td>
                <td>Suppressed</td>                                
                <xsl:if test="($process_quick_fixes = 'true')">
                    <td>qfix</td>
                </xsl:if>
                <td>total</td>
                <td>per 10000</td>                                                           
                <td>Files checked</td>                            
                <td>Files total</td>
                <td>Lines checked</td>                                
                <td>Lines total</td>                                                                
            </tr>
            
            <xsl:variable name="total_time" select="/ResultsSession/CodingStandards/@time"/>
            <xsl:variable name="tchecked_lines" saxon:assignable="yes">0</xsl:variable>
            <xsl:variable name="ttotLns" saxon:assignable="yes">0</xsl:variable>
            <xsl:variable name="tchecked_files" saxon:assignable="yes">0</xsl:variable>
            <xsl:variable name="ttotFiles" saxon:assignable="yes">0</xsl:variable>
            <xsl:for-each select="/ResultsSession/CodingStandards/Projects/Project">
                <xsl:variable name="project_name" select="@name"/>               
                <tr>                                
                    <td>                                    
                        <xsl:value-of select="($project_name)"/>
                    </td>
                    
                    <xsl:variable name="totErrs" select="@totErrs"/>
                    <xsl:variable name="qfixErrs" select="@qfixErrs"/>                                
                    
                    
                    <td>
                        <xsl:value-of select="@suppErrs"/>                                                
                    </td>                                            
                    <xsl:if test="($process_quick_fixes = 'true')">
                        <td>
                            <xsl:value-of select="@qfixErrs"/>
                        </td>
                    </xsl:if>
                    <td>
                        <xsl:value-of select="$totErrs"/>
                    </td>                                            
                    <xsl:variable name="checkedLns" select="@checkedLns"/>
                    <xsl:variable name="errs" saxon:assignable="yes">0</xsl:variable>
                    <xsl:if test="($checkedLns) > 0">
                        <saxon:assign name="errs" select="floor((10000 * $totErrs) div $checkedLns)"/>
                    </xsl:if>
                    <td>
                        <xsl:value-of select="$errs"/>
                    </td>                                        
                    
                    <!-- files -->
                    <xsl:variable name="cchecked_files" select="@checkedFiles"/>
                    <xsl:variable name="ctotFiles" select="@totFiles"/>
                    <saxon:assign name="tchecked_files" select="$tchecked_files + $cchecked_files"/>
                    <saxon:assign name="ttotFiles" select="$ttotFiles + $ctotFiles"/>
                    
                    <td>                                   
                        <xsl:value-of select="($cchecked_files)"/>                                   
                    </td>                                
                    <td>
                        <xsl:value-of select="($ctotFiles)"/>
                    </td>
                    
                    <xsl:variable name="cchecked_lines" select="@checkedLns"/>
                    <xsl:variable name="ctotLns" select="@totLns"/>
                    <saxon:assign name="tchecked_lines" select="$tchecked_lines + $cchecked_lines"/>
                    <saxon:assign name="ttotLns" select="$ttotLns + $ctotLns"/>
                    <td align="right">
                        <xsl:value-of select="($cchecked_lines)"/>
                    </td>                                
                    <td align="right">
                        <xsl:value-of select="($ctotLns)"/>
                    </td>
                </tr>
            </xsl:for-each>
            <tr>
                <!-- total time, problem -->
                <td>
                    <xsl:value-of select="$RES_PARAMETER_TOTAL"/> [<xsl:value-of select="($total_time)"/>]
                </td>                            
                                                    
                        <xsl:if test="not(($cs_projects_nmb) > 0)">
                            
                                <td>0</td>
                                <xsl:if test="($process_quick_fixes = 'true')">
                                    <td>0</td>                   
                                </xsl:if>
                                <td>0</td>
                                <td>0</td>
                                <td>0</td>
                            
                        </xsl:if>
                        <xsl:if test="($cs_projects_nmb) > 0">                            
                                <xsl:call-template name="totErrs_text"/>                            
                        </xsl:if>                                            
                <td>                    
                    <xsl:value-of select="($tchecked_files)"/>                                       
                </td>                
                <td>                    
                    <xsl:value-of select="($ttotFiles)"/>                    
                </td>
                                        

                <td>
                    <xsl:value-of select="($tchecked_lines)"/>                    
                </td>                
                <td>                    
                    <xsl:value-of select="($ttotLns)"/>                    
                </td>
                        
            </tr>
        </table>

    </xsl:template>
            
    <!-- =================  print qfix / total errors ============================ -->
    
    <xsl:template name="totErrs">
    <xsl:variable name="errors_suppr" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="errors_total" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="errors_qfix" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="checkedLns" saxon:assignable="yes">0</xsl:variable>
    <xsl:for-each select="/ResultsSession/CodingStandards/Projects/Project">
    <saxon:assign name="errors_suppr" select="($errors_suppr) + @suppErrs"/>
    <saxon:assign name="errors_total" select="($errors_total) + @totErrs"/>
    <saxon:assign name="errors_qfix" select="($errors_qfix) + @qfixErrs"/>
    <saxon:assign name="checkedLns" select="($checkedLns) + @checkedLns"/>
    </xsl:for-each> 
    <xsl:variable name="errs" saxon:assignable="yes">0</xsl:variable>
    <xsl:if test="($checkedLns) > 0">
    <saxon:assign name="errs" select="floor((10000 * $errors_total) div $checkedLns)"/>
    </xsl:if>   

    <td class="singleborder" align="right" >
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>  
    <b>
    <xsl:value-of select="($errors_suppr)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <xsl:if test="($process_quick_fixes = 'true')">
    <td class="singleborder" align="right" >
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>  
    <b>
    <xsl:value-of select="($errors_qfix)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </xsl:if>
    <td class="singleborder" align="right" >
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>  
    <b>
    <xsl:value-of select="($errors_total)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <td class="singleborder" align="right" >
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>  
    <b>
    <xsl:value-of select="($errs)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </xsl:template> 
    
    <!-- =================  print qfix / total errors / text mode ============================ -->
    
    <xsl:template name="totErrs_text">
        <xsl:variable name="errors_suppr" saxon:assignable="yes">0</xsl:variable>
        <xsl:variable name="errors_total" saxon:assignable="yes">0</xsl:variable>
        <xsl:variable name="errors_qfix" saxon:assignable="yes">0</xsl:variable>
        <xsl:variable name="checkedLns" saxon:assignable="yes">0</xsl:variable>
        <xsl:for-each select="/ResultsSession/CodingStandards/Projects/Project">
            <saxon:assign name="errors_suppr" select="($errors_suppr) + @suppErrs"/>
            <saxon:assign name="errors_total" select="($errors_total) + @totErrs"/>
            <saxon:assign name="errors_qfix" select="($errors_qfix) + @qfixErrs"/>
            <saxon:assign name="checkedLns" select="($checkedLns) + @checkedLns"/>
        </xsl:for-each> 
        <xsl:variable name="errs" saxon:assignable="yes">0</xsl:variable>
        <xsl:if test="($checkedLns) > 0">
            <saxon:assign name="errs" select="floor((10000 * $errors_total) div $checkedLns)"/>
        </xsl:if>   
        
        <td>            
            <xsl:value-of select="($errors_suppr)"/>            
        </td>        
        <xsl:if test="($process_quick_fixes = 'true')">
            <td>
                
                <xsl:value-of select="($errors_qfix)"/>                
            </td>                       
        </xsl:if>
        <td>            
            <xsl:value-of select="($errors_total)"/>            
        </td>        
        <td>       
            <xsl:value-of select="($errs)"/>            
        </td>
    </xsl:template>
       
    <!-- ================= print coding standards active rules ============================ -->
    
    <xsl:template name="cs_active_rules">
    <table width='{$width}' border='0' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>     
    <tr>
    <td>
    <table width='100%' border='0' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td>
    <table width="100%" border="0" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
       <td width="25%"></td>
    </xsl:if>
    <td align="center">
       <div class="small_header"><xsl:value-of select="$RES_PARAMETER_ACTIVE_RULES"/></div>
    </td>
    <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
       <td align="right" width="25%">
          <xsl:call-template name="back_to_top"/>
       </td>
    </xsl:if>
    </tr>
    </table>
    </td>
    </tr>
    <tr><td align="left">
    <table width='100%' cellpadding='0' cellspacing='0' class="doubleborder" bordercolor='{$cs_bdrcolor}'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>      
        <tr><td>
    <xsl:for-each select="/ResultsSession/CodingStandards/Rules/CategoriesList/Category">
    <xsl:call-template name="cs_category">
    <xsl:with-param name="depth" select="0"/>
    </xsl:call-template>
    </xsl:for-each>
    </td></tr>
    </table>
    </td></tr>
    </table>
    </td>
    </tr>
    </table>
    </xsl:template>

    <!-- ================= print subtree of a single coding standards category ============================ -->
    
    <xsl:template name="cs_category">
    <xsl:param name="depth"/>

    <xsl:call-template name="make_indentation">
       <xsl:with-param name="indentation" select="$depth * 4"/>
    </xsl:call-template>
    
    <xsl:variable name="cat" select="@name"/>
    <xsl:variable name="rulesCount" saxon:assignable="yes" select="count(/ResultsSession/CodingStandards/Rules/RulesList/Rule[@cat=($cat)])"/>
    
    <xsl:for-each select=".//Category">
        <xsl:variable name="subCat" select="./@name"/>
        <saxon:assign name="rulesCount" select="$rulesCount + count(/ResultsSession/CodingStandards/Rules/RulesList/Rule[@cat=($subCat)])"/>
    </xsl:for-each>
    
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b>[<xsl:value-of select="$rulesCount"/>/<xsl:value-of select="@total"/>]
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="@desc"/></b>       
    <xsl:call-template name="standards_rule_link_in_tree">
       <xsl:with-param name="id" select="$cat"/>
       <xsl:with-param name="sev"></xsl:with-param>
    </xsl:call-template>
    <br/>
    
    <xsl:for-each select="./Category">
       <xsl:call-template name="cs_category">
          <xsl:with-param name="depth" select="$depth + 1"/>
       </xsl:call-template>
    </xsl:for-each>
    
    <xsl:for-each select="/ResultsSession/CodingStandards/Rules/RulesList/Rule[@cat=($cat)]">
       <xsl:call-template name="cs_category_rule">
          <xsl:with-param name="depth" select="$depth + 1"/>
       </xsl:call-template>
    </xsl:for-each>
    
    </xsl:template>

    <!-- ================= print data a single coding standards rule ============================ -->
    
    <xsl:template name="cs_category_rule">
       <xsl:param name="depth"/>

       <xsl:call-template name="make_indentation">
          <xsl:with-param name="indentation" select="$depth * 4"/>
       </xsl:call-template>
       <xsl:value-of select="@desc"/>
       <xsl:call-template name="standards_rule_link_in_tree">
          <xsl:with-param name="id" select="@id"/>
          <xsl:with-param name="sev" select="@sev"/>
       </xsl:call-template>
       <br/>
       
    </xsl:template>
    
    <!-- =================  print coding standards summary errors ============================ -->
    
    <xsl:template name="cs_error_summary">
    
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>     
    <tr>
    <td>
    
    <table width='100%' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>     
    <xsl:call-template name="cs_summary_title"/>
    <tr><td align="left">
    <div id="cs_cat" style="display:block;">
    <table width='100%' class="doubleborder" cellpadding='0' cellspacing='0' bordercolor='{$cs_bdrcolor}'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>      

    <xsl:variable name="catList" select="/ResultsSession/CodingStandards/Rules/CategoriesList//Category"/>
    <xsl:for-each select="$catList">
    <xsl:call-template name="cstandard">
    <xsl:with-param name="cat" select="@name"/>
    <xsl:with-param name="desc" select="@desc"/>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    </xsl:for-each>
    </table>
    </div>
    <div id="cs_sev" style="display:none;">
    <table width='100%' class="doubleborder" cellpadding='0' cellspacing='0' bordercolor='{$cs_bdrcolor}'>   
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>   
    <xsl:call-template name="cstandard_sev">
    <xsl:with-param name="sev">1</xsl:with-param>
    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_1"/></xsl:with-param>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="cstandard_sev">
    <xsl:with-param name="sev">2</xsl:with-param>
    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_2"/></xsl:with-param>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="cstandard_sev">
    <xsl:with-param name="sev">3</xsl:with-param>
    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_3"/></xsl:with-param>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="cstandard_sev">
    <xsl:with-param name="sev">4</xsl:with-param>
    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_4"/></xsl:with-param>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="cstandard_sev">
    <xsl:with-param name="sev">5</xsl:with-param>
    <xsl:with-param name="sevlabel"><xsl:value-of select="$RES_PARAMETER_SEVERITY_5"/></xsl:with-param>
    <xsl:with-param name="authidx">0</xsl:with-param>
    </xsl:call-template>
    </table>
    </div>
    </td></tr>
    </table>
    </td>
    </tr>
    </table>
    </xsl:template> 

    <!-- =================  print coding standard details sorted by cat ============================ -->
    
    <xsl:template name="cstandard">
    <xsl:param name="cat"/>
    <xsl:param name="desc"/>
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>

    <xsl:variable name="total" saxon:assignable="yes">0</xsl:variable>
    
    <xsl:if test="$authidx > 0">
       <xsl:if test="not(($urgent) = 'true')">
          <saxon:assign name="total" select="results:getTotalValue(./Stats/@authTot,$authidx)"/>
       </xsl:if>    
       <xsl:if test="($urgent) = 'true'">
          <saxon:assign name="total" select="results:getTotalValue(./Stats/@authUrg,$authidx)"/>
       </xsl:if>
    </xsl:if>    
    <xsl:if test="$authidx = 0">
        <saxon:assign name="total" select="./Stats/@total"/>
    </xsl:if>
    
    <xsl:if test="($total) &gt; 0">
    <tr>
    <td>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    [<b><xsl:value-of select="($total)"/></b>]
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <b><xsl:value-of select="($desc)"/></b>
    <xsl:call-template name="standards_rule_link_in_tree">
       <xsl:with-param name="id" select="$cat"/>
       <xsl:with-param name="sev"></xsl:with-param>       
    </xsl:call-template>    
    </td>
    </tr>
    <xsl:variable name="rulesList" select="/ResultsSession/CodingStandards/Rules/RulesList/Rule[@cat=($cat)]"/>
    <xsl:for-each select="$rulesList">
    <xsl:call-template name="cstandard_rule">
    <xsl:with-param name="cat" select="($cat)"/>
    <xsl:with-param name="id" select="@id"/>
    <xsl:with-param name="sev" select="@sev"/>
    <xsl:with-param name="desc" select="@desc"/>
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authidx" select="($authidx)"/>
    <xsl:with-param name="qfix" select="@qfix"/>
    <xsl:with-param name="urgent" select="($urgent)"/>
    </xsl:call-template>
    </xsl:for-each> 
    
    </xsl:if>    
    </xsl:template>
    
    <!-- =================  print coding standard details sorted by severity ============================ -->
    
    <xsl:template name="cstandard_sev">
    <xsl:param name="sev"/>
    <xsl:param name="sevlabel"/>
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>
    
    <xsl:variable name="total" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="severityStats" saxon:assignable="yes" select="/ResultsSession/CodingStandards/Rules/SeverityList/Severity[@id=($sev)]/Stats"/>
    
    <xsl:if test="$authidx > 0">    
       <xsl:if test="not(($urgent) = 'true')">
          <saxon:assign name="total" select="results:getTotalValue($severityStats/@authTot,$authidx)"/>
       </xsl:if>    
       <xsl:if test="($urgent) = 'true'">
          <saxon:assign name="total" select="results:getTotalValue($severityStats/@authUrg,$authidx)"/>
       </xsl:if>
    </xsl:if>    
    <xsl:if test="$authidx = 0">
       <saxon:assign name="total" select="$severityStats/@total"/>
    </xsl:if>
        
    <xsl:if test="($total) &gt; 0">
    <tr>
    <td>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    [<b><xsl:value-of select="($total)"/></b>]
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>        
        <b>
        	<xsl:value-of select="$RES_PARAMETER_SEVERITY"/> 
		    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        	<xsl:value-of select="($sev)"/> - <xsl:value-of select="($sevlabel)"/>       	
       	</b>
    </td>
    </tr>

    <xsl:variable name="rulesList" select="/ResultsSession/CodingStandards/Rules/RulesList/Rule[@sev=($sev)]"/>
    <xsl:for-each select="$rulesList">
    <xsl:call-template name="cstandard_rule">
    <xsl:with-param name="cat" select="@cat"/>
    <xsl:with-param name="id" select="@id"/>
    <xsl:with-param name="sev" select="($sev)"/>
    <xsl:with-param name="desc" select="@desc"/>
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authidx" select="($authidx)"/>
    <xsl:with-param name="qfix" select="@qfix"/>
    <xsl:with-param name="urgent" select="($urgent)"/>

    </xsl:call-template>
    </xsl:for-each>
    
    </xsl:if>
    </xsl:template> 

    <!-- =================  print coding standard rule details ============================ -->
    
    <xsl:template name="cstandard_rule">
    <xsl:param name="cat"/>
    <xsl:param name="id"/>
    <xsl:param name="sev"/>
    <xsl:param name="desc"/>
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="qfix"/>
    <xsl:param name="urgent"/>

    <xsl:variable name="total" saxon:assignable="yes">0</xsl:variable>
        
    <xsl:if test="$authidx > 0">
       <xsl:if test="not(($urgent) = 'true')">
          <saxon:assign name="total" select="results:getTotalValue(./Stats/@authTot,$authidx)"/>         
       </xsl:if>    
       <xsl:if test="($urgent) = 'true'">
          <saxon:assign name="total" select="results:getTotalValue(./Stats/@authUrg,$authidx)"/>
       </xsl:if>
    </xsl:if>    
    <xsl:if test="$authidx = 0">
       <saxon:assign name="total" select="./Stats/@total"/>
    </xsl:if>
        
    <xsl:if test="($total) &gt; 0">
    <tr>
    <td>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    
    [<b><xsl:value-of select="($total)"/></b>]
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($desc)"/>
    <xsl:call-template name="standards_rule_link_in_tree">
       <xsl:with-param name="id" select="($id)"/>
       <xsl:with-param name="sev" select="($sev)"/>
    </xsl:call-template>
    <xsl:if test="($process_quick_fixes = 'true') and (string-length($qfix) > 0)">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="orange"><xsl:value-of select="$RES_PARAMETER_QFIX"/></font>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    </td>
    </tr>
    </xsl:if>
    </xsl:template> 
    
    <!-- ================= print BugDetective error path ============================ -->

    <xsl:template name="bd_dump_path">
        <xsl:param name="identifier"/>        
        <xsl:param name="checkedFilesStyle"/>
        
        <xsl:variable name="html" saxon:assignable="yes"></xsl:variable>
        <xsl:if test="string-length($identifier) > 0">
            <saxon:assign name="html">
                <xsl:call-template name="bd_dump_ElDescList">
                	<xsl:with-param name="descriptors" select="./ElDescList/ElDesc"/>
                	<xsl:with-param name="extraSpace"></xsl:with-param>
                	<xsl:with-param name="isMainMethod">true</xsl:with-param>
                </xsl:call-template>
            </saxon:assign>
        </xsl:if>
        <xsl:if test="string-length($html) > 0">
            <xsl:variable name="violStyle" saxon:assignable="yes"/>
          <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
              <saxon:assign name="violStyle">
                  <xsl:text>display:none</xsl:text>
              </saxon:assign>
          </xsl:if>
          <xsl:variable name="bgColor" saxon:assignable="yes"/>
          <xsl:choose>
              <xsl:when test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                <saxon:assign name="bgColor">
                      <xsl:text>#F5F5F5</xsl:text>
                  </saxon:assign>
              </xsl:when>
              <xsl:otherwise>
                  <saxon:assign name="bgColor">
                      <xsl:text>#FFFFFF</xsl:text>
                  </saxon:assign>
              </xsl:otherwise>
          </xsl:choose>
           <xsl:if test="($checkedFilesStyle = 'true')">
           <tr id="{$identifier}" style="{$violStyle}">
              <td bgcolor="{$bgColor}" style="padding-left:10px"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td><xsl:comment>bd_legend_required_marker</xsl:comment>
              <td bgcolor="{$bgColor}"></td>
              <td bgcolor="{$bgColor}"></td>
              <td bgcolor="{$bgColor}" colspan="3">
                <table width="100%" style="table-layout:fixed">
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>
                <tr><td>
                <pre style="margin:0px;"><xsl:copy-of select="$html" 
                  disable-output-escaping="yes"/></pre>
                  </td></tr>
              </table>
              </td>
           </tr>
           <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>   
           </xsl:if>
           <xsl:if test="not($checkedFilesStyle = 'true')">
           <tr id="{$identifier}" style="{$violStyle}">
              <td bgcolor="{$bgColor}" style="padding-left:10px"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td><xsl:comment>bd_legend_required_marker</xsl:comment>
              <td bgcolor="{$bgColor}"></td>
              <td bgcolor="{$bgColor}" style="padding-right:10px;" colspan="2">
              <table width="100%" style="table-layout:fixed">
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>
                <tr><td>
                    <pre style="margin:0px;"><xsl:copy-of select="$html" disable-output-escaping="yes"/></pre>
                </td></tr>
              </table>
              </td>
           </tr>   
           <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
           </xsl:if>
        </xsl:if>
    </xsl:template> 
    
    <!-- ================= print BugDetective error path ============================ -->
    <xsl:template name="bd_dump_ElDescList">
        <xsl:param name="descriptors"/>
        <xsl:param name="extraSpace"/>
        <xsl:param name="isMainMethod"/>
        
        <xsl:for-each select="$descriptors">
            <xsl:variable name="fontColor" saxon:assignable="yes"/>
            <saxon:assign name="fontColor">
                <xsl:text>gray</xsl:text>
            </saxon:assign>             
            <xsl:if test="not( ($isMainMethod = 'true') and (position() = 1) )">
            	<xsl:text>&#xa;</xsl:text>
            </xsl:if>
            <!-- Cause / Point -->
            <xsl:value-of select="$extraSpace"/>
            <xsl:variable name="space" saxon:assignable="yes"/>
            <saxon:assign name="space">
                <xsl:value-of select="$extraSpace"/>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>
                <xsl:text>&#160;</xsl:text>                
            </saxon:assign>
            <xsl:for-each select="Anns/Ann">
                <xsl:if test="(@kind = 'cause')">
                    <saxon:assign name="fontColor">
                        <xsl:value-of select="$FA_cause_message_color"/>
                    </saxon:assign>
                    <font color="{$fontColor}">
                        <b><xsl:value-of select="@msg"/></b>
                        <xsl:text>&#xa;</xsl:text>
                        <xsl:value-of select="$extraSpace"/>
                    </font>
                </xsl:if>
                <xsl:if test="(@kind = 'point')">
                    <saxon:assign name="fontColor">
                        <xsl:value-of select="$FA_point_message_color"/>
                    </saxon:assign>
                    <font color="{$fontColor}">
                        <b><xsl:value-of select="@msg"/></b>
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <xsl:text>&#xa;</xsl:text>
                        <xsl:value-of select="$extraSpace"/>
                    </font>
                </xsl:if>
            </xsl:for-each>
            
            <!-- JAVA ? -->
            <font color="{$fontColor}">
            <xsl:if test="string-length(@ln ) > 0">
            	<xsl:value-of select="textutil:getLastPathSegment(@srcRngFile)"/>                
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:text>(</xsl:text><xsl:value-of select="@ln"/><xsl:text>):</xsl:text>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
			</font>
            
            <!-- code -->
            <xsl:choose>			
                <xsl:when test="(@ElType = '.')">
                    <font color="gray">
                        <xsl:value-of select="@desc"/>
                    </font>
                </xsl:when>
                <xsl:otherwise>
                     <font color="black">
                        <xsl:value-of select="@desc"/>
                    </font>
                </xsl:otherwise>
	        </xsl:choose>
            <xsl:for-each select="Anns/Ann">
                <font color="{$FA_comment_message_color}">
                    <xsl:if test="(@kind != 'cause' and @kind !='point')">
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <xsl:text>***</xsl:text>
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <xsl:value-of select="@msg"/>
                    </xsl:if>
                </font>
            </xsl:for-each>
            <!-- entering to method -->
            <xsl:call-template name="bd_dump_ElDescList">
                <xsl:with-param name="descriptors" select="ElDescList/ElDesc"/>
                <xsl:with-param name="extraSpace" select="$space"/>
                <xsl:with-param name="isMainMethod">false</xsl:with-param>
            </xsl:call-template>
        </xsl:for-each>
    </xsl:template>
        
    <!-- ================= print BugDetective legend ============================ -->
    
    <xsl:template name='bd_draw_developer_legend'>
       <xsl:param name='auth'/>  
       <xsl:param name='param_urgent'/>

       <xsl:variable name="author_fa_errors" select="tmp" saxon:assignable="yes"/>
       <xsl:if test="not(($param_urgent) = 'true')">
          <saxon:assign name="author_fa_errors" select="count(/ResultsSession/CodingStandards/StdViols/FlowViol[@auth=($auth) and not(@supp='true')])"/>
       </xsl:if>
       <xsl:if test="($param_urgent) = 'true'">
          <saxon:assign name="author_fa_errors" select="count(/ResultsSession/CodingStandards/StdViols/FlowViol[@auth=($auth) and not(@supp='true') and @urgent='true'])"/>
       </xsl:if>
        <xsl:if test="($author_fa_errors > 0)">
            <xsl:call-template name="bd_draw_legend"/>
            <br/>
        </xsl:if>
    </xsl:template>

    <xsl:template name="bd_draw_manager_legend">

        <xsl:variable name="viols_counter" select="count(/ResultsSession/CodingStandards/StdViols/FlowViol)"/>        
        <xsl:if test="($viols_counter > 0)">
            <xsl:call-template name="bd_draw_legend"/>
        </xsl:if>

    </xsl:template>

    <xsl:template name="bd_draw_legend">

            <table width='800' border='0' bordercolor='#999999' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">33% 33% 33%</xsl:attribute>
                </xsl:if>    
                <tr><td colspan="2"><b><xsl:value-of select="$RES_PARAMETER_BUG_DETECTIVE_LEGEND"/><br/><br/></b></td></tr>                
                <tr>
                   <td>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <font color="{$FA_cause_message_color}"><b><xsl:value-of select="$RES_PARAMETER_MESSAGE"/></b></font> - <xsl:value-of select="$RES_PARAMETER_VIOLATION_CAUSE"/>
                   </td><td>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <font color="{$FA_point_message_color}"><b><xsl:value-of select="$RES_PARAMETER_MESSAGE"/></b></font> - <xsl:value-of select="$RES_PARAMETER_VIOLATION_POINT"/></td>
                   <td>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                      <font color="{$FA_comment_message_color}"><b><xsl:value-of select="$RES_PARAMETER_MESSAGE"/></b></font> - <xsl:value-of select="$RES_PARAMETER_PATH_ELEMENT_ANNOTATION"/></td>
                </tr>
                <xsl:comment>bd_legend_present_marker</xsl:comment>
            </table>      

    </xsl:template>
    
    <!-- =================  supp_messages ============================ -->
    
    <xsl:template name="supp_messages">
    <xsl:param name="auth"/>    
    <xsl:variable name="tmp_src_name" select="empty" saxon:assignable="yes"/>
    
    <xsl:variable name="supp_msgs"
        select="count(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)])"/>

    <table width="{$width}" cellpadding="0" cellspacing="0" border="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">25% 25% 25% 25%</xsl:attribute>
        </xsl:if>
    <tr>
        <xsl:call-template name="details_table_auth_header">
    		<xsl:with-param name="auth" select="$auth"/>
    		<xsl:with-param name="number" select="$supp_msgs"/>    		
			<xsl:with-param name="message" select="$RES_PARAMETER_SUPPRESSIONS"/>
			<xsl:with-param name="colspan" select="3"/>
   	  	</xsl:call-template>
    </tr>
    <tr>
    <td colspan="4" align="left">
    <xsl:if test="($supp_msgs) > 0">
    <table width="100%" bgcolor="#FFFFFF" class="doubleborder" bordercolor='{$cs_bdrcolor}' cellpadding="0" cellspacing="0">
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">25% 25% 25% 25%</xsl:attribute>
    </xsl:if>
   	
    <xsl:for-each select="/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)]">
    <xsl:sort select="@suppLoc"/>

    <!--xsl:variable name="smsg" select="@suppMsg"/>    
    <xsl:variable name="id" select="substring-before($smsg,':')"/>
    <xsl:variable name="msg" select="substring-after($smsg,':')"/-->
    <xsl:variable name="line" select="@suppLine"/>
    <xsl:variable name="id" select="@suppRule"/>
    <xsl:variable name="msg" select="@suppMsg"/>
    <xsl:variable name="reason" select="@suppRsn"/>
    <xsl:variable name="src_name" select="@suppLoc"/>
    
    <xsl:if test="not($tmp_src_name = $src_name)">      
    <tr>    
    <td style="padding-left:10px;padding-right:10px" colspan="4"><b>
    <xsl:value-of select="($src_name)"/></b>
    </td>
    </tr>    
    </xsl:if>
    
    <tr>
    <td style="padding-left:10px" width="6%">
    <font class="gray"><xsl:value-of select="($line)"/>: </font>
    </td>
    <td>
    <xsl:value-of select="($msg)"/>
    </td>
    <td>
    <xsl:value-of select="($reason)"/>
    </td>
    <td style="padding-right:10px" align="right">
    <font class="gray"><xsl:value-of select="($id)"/></font>
    </td>
    </tr>
    
    <saxon:assign name="tmp_src_name" select="$src_name"/>

    </xsl:for-each> 
    </table>
    </xsl:if>
    </td>
    </tr>       
    <tr>
    <td colspan="3"><br/></td>
    </tr>
    </table>
    </xsl:template>
    
    <!-- =================  print standards tested files details (1)  ============================ -->
    
    <xsl:template name="standards_tested_files_details">
        <xsl:if test="($static_details) > 0">
            <table width='{$width}' border='0' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>               
                <tr>
                    <td>
                        <xsl:call-template name="standards_tested_files_summary"/>
                    </td>
                </tr>
            </table>
        </xsl:if>
    </xsl:template>    
    
    <!-- =================  print standards tested files summary (2) ============================ -->
    
    <xsl:template name="standards_tested_files_summary">
    
       <xsl:variable name="expand_cs_details" select="'javascript:expandCSDetails()'"/>   
       <xsl:variable name="collapse_cs_details" select="'javascript:collapseCSDetails()'"/>   
    
       <table width='100%' border='0' cellpadding='0' cellspacing='0'>
          <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
          </xsl:if>               
       <tr><td>
         <table width="100%" border="0" cellpadding="0" cellspacing="0">
             <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">100%</xsl:attribute>
             </xsl:if>               
          <tr>
          <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
            <td width="40%"></td>
          </xsl:if>
          <td width="20%" align='center'>
            <div class="small_header"><xsl:value-of select="$RES_PARAMETER_STANDARDS_TESTED_FILES_DETAILS"/></div>

          </td>
          <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">      
          <td align="right" width="40%">
             <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="$expand_cs_details"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
                <xsl:with-param name="class">gray_link</xsl:with-param>
                <xsl:with-param name="id" select="expand_cs_details"/>
                <xsl:with-param name="email_class">red2</xsl:with-param>
             </xsl:call-template>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="$collapse_cs_details"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
                <xsl:with-param name="class">gray_link</xsl:with-param>
                <xsl:with-param name="id" select="collapse_cs_details"/>
                <xsl:with-param name="email_class">red2</xsl:with-param>
             </xsl:call-template>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:call-template name="back_to_top"/>
          </td>
          </xsl:if> 
          </tr>
        </table>
       </td></tr>
       <tr><td>
       <table width="100%" class="doubleborder" cellpadding="0" cellspacing="0" bordercolor='{$cs_bdrcolor}'>
       <xsl:if test="($report_format_mode='pdf')">
           <xsl:attribute name="cols">100%</xsl:attribute>
       </xsl:if>    
       <tr><td align="left">
          <xsl:if test="($static_details) > 0">
          <saxon:assign name="globalIndex" select="0"/>
          <ul class="root" id="cs_foldinglist">
            <xsl:for-each select="/ResultsSession/CodingStandards/TestedFilesDetails/*">
                <xsl:call-template name="standards_tested_files_tree">
                    <xsl:with-param name="depth">0</xsl:with-param>
                    <xsl:with-param name="canBreakHere" select="false"/>
                </xsl:call-template>
            </xsl:for-each>
          </ul>
          </xsl:if>
          <xsl:if test="not(($static_details) > 0)">
            <xsl:value-of select="$RES_PARAMETER_NOT_AVAILABLE"/>
          </xsl:if>
       </td></tr>
       </table>
       </td></tr>
       </table>
    </xsl:template>
    
    <!-- =================  display standards tree nodes (3) ============================ -->
    
    <xsl:template name="standards_tested_files_tree">
        <xsl:param name="depth"/>
        <xsl:param name="canBreakHere"/>
        
        <xsl:variable name="showViolations" select="boolean($dev_errors = 'true' and ((@total) > 0) and string-length(@loc) > 0)"/>
        <xsl:variable name="showSuppressions" select="boolean($suppr_msgs = 'true' and (@supp > 0) and string-length(@loc) > 0)"/>
        <xsl:variable name="isExpandable" select="boolean(not($report_type = $email_report) and ( (count(./*) > 0) or $showViolations = 'true' or $showSuppressions = 'true') )"/>
       	<xsl:if test="($report_format_mode='pdf')">
       		<xsl:if test="$canBreakHere">		
			<xsl:if test="$globalIndex &gt; $breakingSize * 2">
				<BREAK-TABLE />
				<saxon:assign name="globalIndex" select="0" />
			</xsl:if>
			</xsl:if>		
       	</xsl:if> 
        <xsl:call-template name="standards_details_tree_node">
            <xsl:with-param name="name" select="@name"/>
            <xsl:with-param name="supp" select="@supp"/>
	    <xsl:with-param name="total" select="@total"/>
	    <xsl:with-param name="depth" select="$depth"/>
            <xsl:with-param name="expandable" select="$isExpandable"/>
        </xsl:call-template>
        <ul id="cs_foldinglist">            
        <xsl:if test="($depth > 1) and not($report_type = $email_report)">
           <xsl:attribute name="style">display:none</xsl:attribute>
        </xsl:if>
        <xsl:if test="$showViolations = 'true' or $showSuppressions = 'true'">
           <li id="item">
            <table width="89%" class="details" cellspacing="0" border='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">1% 4% 5% 50% 20% 20%</xsl:attribute>
            </xsl:if>
                         
           <xsl:if test="$showViolations = 'true'">
              <xsl:call-template name="standards_details_static_violations">
                 <xsl:with-param name="location" select="@loc"/>
                 <xsl:with-param name="locType" select="@locType"/>
                 <xsl:with-param name="tasksCount" select="@total"/>                
              </xsl:call-template>
           </xsl:if>
           <xsl:if test="$showSuppressions = 'true'">
              <xsl:call-template name="standards_details_supp_messages">
                 <xsl:with-param name="location" select="@loc"/>
              </xsl:call-template>
           </xsl:if>        
           </table>
           </li>
        </xsl:if>
        <xsl:variable name="childCounter" select="0" saxon:assignable="yes"/>
        <xsl:for-each select="./*">
           <xsl:sort select="@name"/>
           <saxon:assign name="childCounter" select="$childCounter + 1"/>
           <xsl:call-template name="standards_tested_files_tree">
              <xsl:with-param name="depth" select="$depth + 1"/>
              <xsl:with-param name="canBreakHere" select="($childCounter > 1)"/>
           </xsl:call-template>
        </xsl:for-each>
        </ul>		
    </xsl:template>

    <!-- =================  print standards details tree node (4) ============================ -->
    
    <xsl:template name="standards_details_tree_node">
        <xsl:param name="name"/>
        <xsl:param name="supp"/>
	<xsl:param name="total"/>
	<xsl:param name="depth"/>
        <xsl:param name="expandable"/>

        <xsl:variable name="li_id" saxon:assignable="yes">cs_foldheader</xsl:variable>
        <xsl:if test="not($expandable)">
            <saxon:assign name="li_id">item</saxon:assign>
        </xsl:if>

        <xsl:variable name="font_style" saxon:assignable="yes" select="'green'"/>
        <xsl:if test="($total > 0)">
            <saxon:assign name="font_style" select ="'red'"/>
        </xsl:if>
        
        <li id="{$li_id}">
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:if test="$expandable = 'true'">
                <font color="{$expand_color}">+</font>
            </xsl:if>
            <xsl:if test="not($expandable = 'true')">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>[<b><xsl:value-of
               select="($supp)"/></b>/<font class="{$font_style}"><b><xsl:value-of select="$total"/></b></font>]                
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <b><xsl:value-of select="($name)"/></b>	
            <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
       </li>    

    </xsl:template>
    
    <!-- =================  print static violations for tested files details (5) ============================ -->
    
    <xsl:template name="standards_details_static_violations">
        <xsl:param name="location"/>
        <xsl:param name="locType"/>
        <xsl:param name="tasksCount"/>
        
       <xsl:if test="($dev_errors='true') and ($suppr_msgs='true')">
          <tr><td colspan="6"><b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>:<xsl:value-of select="($nbsp)"
           disable-output-escaping="yes"/><xsl:value-of select="($tasksCount)"/>
           </td></tr>
       </xsl:if>           

        <xsl:variable name="violationsList" saxon:assignable="yes"/>
        <xsl:if test="$locType = 'sym'">
            <saxon:assign name="violationsList" select="/ResultsSession/CodingStandards/StdViols/*[not(@supp='true') and (@locType=$locType) and (@resFile=$location)]"/>
        </xsl:if>
        <xsl:if test="$locType = 'sr'">
            <saxon:assign name="violationsList" select="/ResultsSession/CodingStandards/StdViols/*[not(@supp='true') and (@locType=$locType) and (@locFile=$location)]"/>
        </xsl:if>
        <xsl:if test="$locType = 'rmt'">
            <saxon:assign name="violationsList" select="/ResultsSession/CodingStandards/StdViols/*[not(@supp='true') and (@locType=$locType) and (@uri=$location)]"/>
        </xsl:if>
   
        <xsl:for-each select="$violationsList">
            <xsl:sort select='@ln' data-type='number'/>
            <xsl:variable name="fileName" select="@resFile" saxon:assignable="yes"/>    
            <xsl:if test="string-length(@locFile) > 0">
                <saxon:assign name="fileName" select="@locFile"/>
            </xsl:if>     
            <xsl:if test="string-length(@uri) > 0">
                <saxon:assign name="fileName" select="@uri"/>
            </xsl:if>     
    
            <xsl:variable name="rule" select="@rule"/>
            <xsl:variable name="sev" select="@sev"/>
            <xsl:variable name="violationID" saxon:assignable="yes"/>
            <saxon:assign name="violationID">
                <xsl:text>ViolId</xsl:text>
                <xsl:value-of select="$globalIndex"/>
                <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
            </saxon:assign>
            
            <tr valign="top">
            <xsl:if test="((local-name()='FlowViol') or (local-name()='DupViol')) and not(($report_type) = ($email_report))">
                <xsl:attribute name="id"><xsl:value-of select="($violationID)"/>H</xsl:attribute>
                <xsl:attribute name="style">cursor:pointer</xsl:attribute>
                <xsl:attribute name="onclick">javascript:expandViolation(&#39;<xsl:value-of select="($violationID)"/>H&#39;,&#39;<xsl:value-of select="($violationID)"/>&#39;, &#39;0&#39;)</xsl:attribute>
            </xsl:if>
            
            <td width="2%"></td>
            <td width="1%" align="right">
            <xsl:if test="(local-name()='FlowViol' or local-name()='DupViol') and not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <font class="{$expand_color}"><span>+</span></font>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
            </td>
            <td width="2%" align="right">
            <xsl:variable name="ln" select="@ln"/>
            <xsl:if test="not($ln = '-1')"> 
                <font class="gray"><xsl:value-of select="($ln)"/>:<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></font>
            </xsl:if>
            </td>
            <td>
            <xsl:value-of select="@msg"/>
            <xsl:variable name="rev" select="@rev"/>
            <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <font class="gray"><xsl:value-of select="($rev)"/></font>
            </xsl:if>
            </td><td width="10%" nowrap="nowrap">

               <xsl:variable name="auth" select="@auth"/>
               <xsl:variable name="authid" select="/ResultsSession/Authors/Author[@name=($auth)]/@id"/>
            
               <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
               <xsl:call-template name="custom_standards_author_link">
                  <xsl:with-param name="auth" select="($auth)"/>
                  <xsl:with-param name="authid" select="($authid)"/>
                  <xsl:with-param name="hasAuthorTasks" select="'true'"/>
                  <xsl:with-param name="link_class">gray_link</xsl:with-param>
                  <xsl:with-param name="font_class">gray2</xsl:with-param>
               </xsl:call-template>
               <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            
            </td><td align="right" width="10%" nowrap="nowrap">
               <xsl:call-template name="standards_rule_link">
                  <xsl:with-param name="rule" select="($rule)"/>
                  <xsl:with-param name="sev" select="($sev)"/>
               </xsl:call-template>
            </td></tr>
            <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>            
            <xsl:if test="local-name()='FlowViol'">                                    
               <xsl:call-template name="bd_dump_path">
          		<xsl:with-param name="identifier" select="$violationID"/>
          		<xsl:with-param name="checkedFilesStyle">true</xsl:with-param>        
       		   </xsl:call-template>
            </xsl:if>             
            <xsl:if test="(local-name()='DupViol')">
               <xsl:call-template name="dup_path">
                  <xsl:with-param name="checkedFilesStyle">true</xsl:with-param>
                  <xsl:with-param name="violationID" select="$violationID"/>
               </xsl:call-template>                    
            </xsl:if>
        </xsl:for-each>
    </xsl:template>
    
    <!-- =================  dup violation path locations ============================ -->
    
    <xsl:template name="dup_path">
      <xsl:param name="checkedFilesStyle"/>
      <xsl:param name="violationID"/>
      <xsl:variable name="violStyle" saxon:assignable="yes"/>
      <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
            <saxon:assign name="violStyle">
                  <xsl:text>display:none</xsl:text>
            </saxon:assign>
      </xsl:if>
      <xsl:variable name="bgColor" saxon:assignable="yes"/>
      <xsl:choose>
            <xsl:when test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">
                  <saxon:assign name="bgColor">
                        <xsl:text>#F5F5F5</xsl:text>
                  </saxon:assign>
            </xsl:when>
            <xsl:otherwise>
                  <saxon:assign name="bgColor">
                        <xsl:text>#FFFFFF</xsl:text>
                  </saxon:assign>
            </xsl:otherwise>
      </xsl:choose>
      <xsl:variable name="colSpan" saxon:assignable="yes" />

      <tr id="{$violationID}" style="{$violStyle}">
      <td bgcolor="{$bgColor}" style="padding-left:10px" class="tree"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
      <td bgcolor="{$bgColor}"></td>

      <xsl:if test="($checkedFilesStyle = 'true')">
        <saxon:assign name="colSpan">3</saxon:assign>
        <td bgcolor="{$bgColor}" class="tree"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
      </xsl:if>
      <xsl:if test="($checkedFilesStyle = 'false')">
        <saxon:assign name="colSpan">2</saxon:assign>
      </xsl:if>

      <td bgcolor="{$bgColor}" style="padding-right:10px" colspan="{$colSpan}" class="tree">
        <pre style="margin:0px;">
        <xsl:for-each select="ElDescList/ElDesc[string-length(@supp)=0]">
          <xsl:if test="(position() != 1)">
            <xsl:text>&#xa;</xsl:text>
          </xsl:if>
          <xsl:value-of select="@desc"/>
        </xsl:for-each>
        </pre>
      </td>
      </tr>
    </xsl:template>
    
    <!-- =================  standards details supp messages (6) ============================ -->
    
    <xsl:template name="standards_details_supp_messages">
       <xsl:param name="location"/>
       
       <xsl:variable name="supp_msgs"
           select="count(/ResultsSession/CodingStandards/Supps/Supp[@suppLoc=($location)])"/>
       
       <xsl:if test="($dev_errors = 'true') and ($suppr_msgs = 'true')">
       <tr><td colspan="6"><b><xsl:value-of select="$RES_PARAMETER_SUPPRESSIONS"/></b>:<xsl:value-of select="($nbsp)"
           disable-output-escaping="yes"/><xsl:value-of select="($supp_msgs)"/></td></tr>
       </xsl:if>
    
       <xsl:for-each select="/ResultsSession/CodingStandards/Supps/Supp[@suppLoc=($location)]">
       <xsl:sort select="@suppLoc"/>

       <xsl:variable name="id" select="@suppRule"/>
       <xsl:variable name="msg" select="@suppMsg"/>
       <xsl:variable name="reason" select="@suppRsn"/>
       <xsl:variable name="line" select="@suppLine"/>
       <xsl:variable name="auth" select="@suppAuth"/>
       <xsl:variable name="authid" select="/ResultsSession/Authors/Author[@name=($auth)]/@id"/>
    
       <tr valign="top"><td width="2%"/><td width="1%"/><td width="1%" align="right">
       <font class="gray"><xsl:value-of select="($line)"/>:<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></font></td>       
       <td width="76%"><xsl:value-of select="($msg)"/>
       <xsl:if test="string-length($reason) > 0">             
       	<br/>
       	<font class="gray"><xsl:value-of select="$RES_PARAMETER_REASON"/></font><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($reason)"/>
       </xsl:if>
       </td><td width="10%" nowrap="nowrap">
       
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <xsl:call-template name="custom_standards_author_link">
          <xsl:with-param name="auth" select="($auth)"/>
          <xsl:with-param name="authid" select="($authid)"/>
          <xsl:with-param name="hasAuthorTasks" select="boolean($supp_msgs > 0)"/>
          <xsl:with-param name="link_class">gray_link</xsl:with-param>
          <xsl:with-param name="font_class">gray2</xsl:with-param>
       </xsl:call-template>
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       
       </td><td align="right" width="10%" nowrap="nowrap">
       <font class="gray"><xsl:value-of select="($id)"/></font>
       </td></tr>
       </xsl:for-each>
    </xsl:template>
    
    <!-- =================  print author's link for standards ============================ -->

    <xsl:template name="standards_author_link">
       <xsl:param name="auth"/>
       <xsl:param name="authid"/>
       <xsl:param name="hasAuthorRecommendedTasks"/>
       <xsl:param name="hasAuthorTasks"/>

       <xsl:variable name="link_class" saxon:assignable="yes">blue_link</xsl:variable>
       <xsl:variable name="font_class" saxon:assignable="yes">blue</xsl:variable>
        
       <xsl:if test="not($hasAuthorRecommendedTasks = 'true')">
          <saxon:assign name="link_class">green_link</saxon:assign>
          <saxon:assign name="font_class">green</saxon:assign>
       </xsl:if>
       
       <xsl:call-template name="custom_standards_author_link">
          <xsl:with-param name="auth" select="($auth)"/>
          <xsl:with-param name="authid" select="($authid)"/>
          <xsl:with-param name="hasAuthorTasks" select="$hasAuthorTasks"/>
          <xsl:with-param name="link_class" select="$link_class"/>
          <xsl:with-param name="font_class" select="$font_class"/>
       </xsl:call-template>
       
    </xsl:template>
    
    <!-- =================  print custom author's link for standards ============================ -->
    
    <xsl:template name="custom_standards_author_link">
       <xsl:param name="auth"/>
       <xsl:param name="authid"/>
       <xsl:param name="hasAuthorTasks"/>
       <xsl:param name="link_class"/>
       <xsl:param name="font_class"/>
       
       <xsl:if test="($hasAuthorTasks) = 'true'">
    
       <xsl:if test="(($dev_reports) = 'true') and (not(($report_type) = ($email_report)) or ($report_format_mode='pdf'))">   
          <xsl:variable name="author_html" select="concat($dev_reports_prefix,$authid,'.html#cst_',$authid)"/>
          <xsl:variable name="href" saxon:assignable="yes" select="concat('javascript:openWin(',$qt,$author_html,$qt,')')"/>
          <xsl:if test="($report_type) = ($tcm_report)">
             <xsl:variable name="dev_rep_name" select="concat($dev_reports_prefix,$authid,'.html')"/>
             <saxon:assign name="href" select="concat('javascript:openDevReport(',$qt,$dev_rep_name,$qt,')')"/>
          </xsl:if>
          <xsl:call-template name="standard_link_ref">
             <xsl:with-param name="href" select="($href)"/>
             <xsl:with-param name="label" select="($auth)"/>
             <xsl:with-param name="class" select="($link_class)"/>
          </xsl:call-template>       
       </xsl:if>
    
       <xsl:if test="(($dev_errors) = 'true') and ((($dev_reports) = 'false') or (($report_type) = ($email_report))) and not($report_format_mode='pdf')">
          <a class="{$link_class}" href="#cs_{$authid}"><xsl:value-of select="($auth)"/></a>
       </xsl:if>
    
       <xsl:if test="(($dev_errors) = 'false') and (($dev_reports = 'false') or (($report_type) = ($email_report))) and not($report_format_mode='pdf')">
          <font class="{$font_class}"><xsl:value-of select="($auth)"/></font>
       </xsl:if>
         
       </xsl:if>
       
       <xsl:if test="not(($hasAuthorTasks) = 'true')">
          <font class="{$font_class}"><xsl:value-of select="($auth)"/></font>
       </xsl:if>
    
    </xsl:template>

    <!-- =================  print rule's link ============================ -->

    <xsl:template name="standards_rule_link">
       <xsl:param name="rule"/>
       <xsl:param name="sev"/>
       
       <xsl:variable name="label" select="concat($rule,'-',$sev)"/>
       <xsl:if test="string-length($rules_dir_path) > 0">
          <xsl:variable name="rule_html"
               select="concat('javascript:openWin(',$qt,$rules_dir_path,$rule,'.html',$qt,')')"/>
          <xsl:call-template name="standard_link_ref">
             <xsl:with-param name="href" select="($rule_html)"/>
             <xsl:with-param name="label" select="($label)"/>
             <xsl:with-param name="class">gray_link</xsl:with-param>
          </xsl:call-template>
       </xsl:if>
       <xsl:if test="string-length($rules_dir_path) = 0">
          <font class="gray"><xsl:value-of select="($label)"/></font>
       </xsl:if>
    
    </xsl:template>    
         	
    <!-- =================  print rule's and category's link in tree ============================ -->

    <xsl:template name="standards_rule_link_in_tree">
       <xsl:param name="id"/>
       <xsl:param name="sev"/>

       <xsl:variable name="label" saxon:assignable="yes"></xsl:variable>

       <xsl:if test="string-length($sev) > 0">
            <saxon:assign name="label" select="concat('(',$id,'-',$sev,')')"/>
       </xsl:if>
       <xsl:if test="string-length($sev) = 0">
            <saxon:assign name="label" select="concat('(',$id,')')"/>
       </xsl:if>
    
       <xsl:if test="string-length($rules_dir_path) > 0">
          <xsl:variable name="rule_html" 
            select="concat('javascript:openWin(',$qt,$rules_dir_path,$id,'.html',$qt,')')"/>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <xsl:call-template name="standard_link_ref">
             <xsl:with-param name="href" select="($rule_html)"/>
             <xsl:with-param name="label" select="($label)"/>
             <xsl:with-param name="class">gray_link</xsl:with-param>
          </xsl:call-template>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </xsl:if>
       <xsl:if test="string-length($rules_dir_path) = 0">
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <font class="gray">
             <xsl:value-of select="($label)"/>
          </font>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </xsl:if>
    
    </xsl:template>   
	
	
	
	
	
	
	
    <!--xsl:include href="res_generation.xsl" /-->
	<!-- =================  print generation menu ============================ -->
    
    <xsl:template name="display_generation_menu">
	<xsl:param name="auth"/>
    
    <xsl:variable name="href" saxon:assignable="yes">#tg</xsl:variable>
    <xsl:if test="$auth">
    	<saxon:assign name="href" select="concat('#tgt_',$auth)"/>    	
    </xsl:if>
                      
	<xsl:if test="($generation) > 0">
    <xsl:call-template name="display_linked_menu_item">
  	 <xsl:with-param name="text" select="$RES_PARAMETER_TEST_GENERATION" />
     <xsl:with-param name="link" select="$href" />
    </xsl:call-template>
	</xsl:if>       
    </xsl:template>

    <!-- =================  print generation ============================ -->
    
    <xsl:template name="display_generation">
    
       <!-- print test generation header -->
       <xsl:if test="($generation) > 0">
          <br/>
          <xsl:call-template name="tg_header"/>
       </xsl:if>

       <!-- print test generation summary info -->
       <xsl:if test="($tg_projects_info_nmb) > 0">
          <br/>
          <xsl:call-template name="tg_summary_info"/>
    
          <xsl:if test="($authors_details) = 'true'">
             <br/>
             <xsl:if test="($tg_info_nmb) > 0">
                <xsl:call-template name="tg_authors_summary"/>
                <br/>
             </xsl:if>    
             <!-- print generation error details info for each auth -->
             <xsl:if test="($tg_info_nmb) > 0 and ($dev_errors) = 'true'">
                <table width='{$width}' border='0' bordercolor='{$exec_bcolor}' cellpadding='0' cellspacing='0'>
                   <xsl:if test="($report_format_mode='pdf')">
                      <xsl:attribute name="cols">80% 10% 10%</xsl:attribute>
                   </xsl:if>
                   <xsl:call-template name="tg_details_info"/>
                </table>
             </xsl:if>
          </xsl:if>
          
       </xsl:if>
    
       <!-- print test generation msg -->  
       <xsl:if test="($generation) > 0 and not(($tg_projects_info_nmb) > 0)">
          <br/>
          <!--a name="tg"></a-->
          <xsl:call-template name="checker_error">
             <xsl:with-param name="title"></xsl:with-param>
             <xsl:with-param name="msg"><xsl:value-of select="$RES_PARAMETER_NO_RESOURCES_FOUND"/></xsl:with-param>
             <xsl:with-param name="last_author"><xsl:value-of select="$RES_PARAMETER_UNKNOWN"/></xsl:with-param>
             <xsl:with-param name="color" select="($exec_bcolor)"/>
             <xsl:with-param name="bcolor" select="($exec_bdrcolor)"/>
             <xsl:with-param name="stdalone">false</xsl:with-param>
             <xsl:with-param name="failure">true</xsl:with-param>
          </xsl:call-template>
          <br/>
       </xsl:if>
          
    </xsl:template>    
    
    <!-- =================  print checker error ============================ -->
    
    <xsl:template name="checker_error">
    <xsl:param name="title"/>
    <xsl:param name="msg"/>
    <xsl:param name="last_author"/>
    <xsl:param name="color"/>
    <xsl:param name="bcolor"/>
    <xsl:param name="stdalone"/>
    <xsl:param name="failure"/>

    <table class="singleborder" width='{$width}' bordercolor='{$bcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">30% 70%</xsl:attribute>
        </xsl:if>
    <xsl:if test="not(boolean($stdalone))">
    <tr>
    <td class="singleborder" align="left" colspan="2" bgcolor="{$color}" nowrap="nowrap">
    <b><xsl:value-of select="($title)"/></b>
    <a class="red_link" href="#top"> ^ </a>
    </td>
    </tr>
    </xsl:if>
    
    <xsl:if test="boolean($stdalone)">        
    <tr>
    <td class="singleborder" align="center" bgcolor="{$color}">
    <xsl:if test="not($failure = 'true')">
        <b><xsl:value-of select="$RES_PARAMETER_ERROR"/></b>
    </xsl:if>
    <xsl:if test="$failure = 'true'">
        <b><xsl:value-of select="$RES_PARAMETER_FAILURE"/></b>
    </xsl:if>
    </td>
    <td class="singleborder" align="center" bgcolor="{$color}">
        <b><xsl:value-of select="$RES_PARAMETER_AUTHOR"/></b>
    </td>
    </tr>
    </xsl:if>
    <tr>
    <td class="singleborder" align="center">
    <xsl:value-of select="($msg)"/>
    </td>
    <td class="singleborder" align="center">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($last_author)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </tr>
    <xsl:if test="not(boolean($stdalone))">
    <tr>
    <td class="singleborder" align="left" colspan="2" bgcolor="{$color}"><font class="small">-</font></td>
    </tr>
    </xsl:if>
    </table>
    </xsl:template>
    
    <!-- =================  print generation header ============================ -->
    
    <xsl:template name="tg_header">
    <xsl:param name="ref"/>
    <xsl:if test="not(string-length($ref) > 0)">
    <a name="tg"></a>
    </xsl:if>   
    <xsl:if test="string-length($ref) > 0">
    <a name="{$ref}"></a>
    </xsl:if>   
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">25% 50% 25%</xsl:attribute>
        </xsl:if>
    <tr>
    <td width="25%"></td>
    <td align="center">    
        <div class="header"><xsl:value-of select="$RES_PARAMETER_TEST_GENERATION"/></div>    
    </td>
    <td align="right" width="25%" valign="bottom">
	  	<xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
           <xsl:call-template name="back_to_top"/>
        </xsl:if>
   		<saxon:assign name="first_back_to_top">false</saxon:assign>
    </td>
    </tr>
    </table>
    </xsl:template>
  
    <!-- =================  print generation summary info ============================ -->
    
    <xsl:template name="tg_summary_info">
    <table width='{$width}' border='0' bordercolor="{$exec_bdrcolor}" cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td>
    <table class="singleborder" width='100%' bordercolor="{$exec_bdrcolor}" cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">49% 17% 17% 17%</xsl:attribute>
        </xsl:if>
    <tr>
    <td class="singleborder" width="50%" align='center' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_PROJECT_NAME"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
    <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_CHECKED_FILES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
    <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_TEST_FILES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
    <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_NEW_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
    </tr>
    <xsl:variable name="total_time" select="/ResultsSession/Generation/@time"/>
    <xsl:variable name="tfiles_checked" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="ttest_classes" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="ttest_cases" saxon:assignable="yes">0</xsl:variable>
    <xsl:for-each select="/ResultsSession/Generation/Projects/GenerationProjectInfo">
    <xsl:variable name="project_name" select="@project"/>   
    <tr>
    <!-- project name -->
    <td class="singleborder" align="left"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($project_name)"/></td>
    <!-- checked files -->
    <xsl:variable name="cfiles_checked" select="@filesChecked"/>
    <saxon:assign name="tfiles_checked" select="$tfiles_checked + $cfiles_checked"/>
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($cfiles_checked)"/> 
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <!-- tests classes -->
    <xsl:variable name="ctest_classes" select="@testCls"/>
    <saxon:assign name="ttest_classes" select="$ttest_classes + $ctest_classes"/>
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($ctest_classes)"/> 
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <!-- tests cases -->
    <xsl:variable name="ctest_cases" select="@testCases"/>
    <saxon:assign name="ttest_cases" select="$ttest_cases + $ctest_cases"/>
    <td class="singleborder" align="right">  
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($ctest_cases)"/> 
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </tr>
    </xsl:for-each>
    <tr>
    <td class="singleborder" align="left">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <b><xsl:value-of select="$RES_PARAMETER_TOTAL"/></b> [<xsl:value-of select="($total_time)"/>]
    </td>
      <!-- files checked -->
    <td class="singleborder" align="right">  
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <b>
    <xsl:value-of select="($tfiles_checked)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
      <!-- total test classes -->
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <b>
    <xsl:value-of select="($ttest_classes)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <!-- total test cases -->
    <td class="singleborder" align="right">  
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <b>
    <xsl:value-of select="($ttest_cases)"/>
    </b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </tr>
    </table>
    </td>
    </tr>
    </table>
    </xsl:template>

    <!-- =================  print test generation auth info 2 ============================ -->
    
    <xsl:template name="tg_author_info_2">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    
    <xsl:variable name="author_cs_violations" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
    <xsl:variable name="author_tcases" 
        select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)"/>
    <xsl:variable name="author_exec_violations" 
        select="count(/ResultsSession/Exec/ExecViols/ExecViol[@auth=($auth)])"/>
    <xsl:variable name="author_cs_supp" 
        select="sum(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)]/@suppCount)"/>
    <xsl:variable name="enable_supp" saxon:assignable="yes">0</xsl:variable>
    <xsl:if test="($suppr_msgs = 'true') and (($author_cs_supp) > 0)">
    <saxon:assign name="enable_supp">1</saxon:assign>
    </xsl:if>
       
    <tr>
    <td class="singleborder" align="left">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/> 
    
    <xsl:variable name="author_all_tasks" select="($author_cs_violations) + ($author_tcases) + ($author_exec_violations) + ($enable_supp)"/>
    
    <xsl:if test="($author_all_tasks) > 0">
    <xsl:if test="(($dev_reports) = 'true') and not(($report_type) = ($email_report))">
    <xsl:variable name="author_html" select="concat($dev_reports_prefix,$authid,'.html#tgt_',$authid)"/>
    <xsl:variable name="href" saxon:assignable="yes" select="concat('javascript:openWin(',$qt,$author_html,$qt,')')"/>
    <xsl:if test="($report_type) = ($tcm_report)">
       <xsl:variable name="dev_rep_name" select="concat($dev_reports_prefix,$authid,'.html')"/>
       <saxon:assign name="href" select="concat('javascript:openDevReport(',$qt,$dev_rep_name,$qt,')')"/>
    </xsl:if>
    <xsl:call-template name="standard_link_ref">
    <xsl:with-param name="href" select="($href)"/>
    <xsl:with-param name="label" select="($auth)"/>
    <xsl:with-param name="class">blue_link</xsl:with-param>
    </xsl:call-template>
    </xsl:if>
    <xsl:if test="(($dev_errors) = 'true') and ((($dev_reports) = 'false') or (($report_type) = ($email_report)))">
    <a class="blue_link" href="#tg_{$authid}"><xsl:value-of select="($auth)"/></a>
    </xsl:if>
    <xsl:if test="(($dev_errors) = 'false') and (($dev_reports = 'false') or (($report_type) = ($email_report)))">
    <font class="blue">
    <xsl:value-of select="($auth)"/>
    </font>
    </xsl:if>
        
    </xsl:if>
    <xsl:if test="not(($author_all_tasks) > 0)">
    <font class="blue">
    <xsl:value-of select="($auth)"/>
    </font>
    </xsl:if>
    </td>
    <td class="singleborder" align="center">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($author_tcases)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    </tr>
    </xsl:template>
    
    <!-- =================  print junit auth list info ============================ -->
    
    <xsl:template name="tg_author_list_info">    
        <xsl:for-each select="/ResultsSession/Authors/Author">
    
            <xsl:call-template name="tg_author_info_2">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
            </xsl:call-template>

       </xsl:for-each> 
    </xsl:template>
    
    <!-- =================  tg_authors_summary ============================ -->
    
    <xsl:template name="tg_authors_summary">
    
    <xsl:call-template name="authors_header"/>
    <table class="singleborder" align="center" width='{$authors_width}' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">30% 70%</xsl:attribute>
        </xsl:if>
       <tr align="center"  bgcolor="{$exec_bcolor}">
       <td class="singleborder" width="50%" align="center">
           <b><xsl:value-of select="$RES_PARAMETER_AUTHOR"/></b>
       </td>
       <td class="singleborder" align='center'>
           <b><xsl:value-of select="$RES_PARAMETER_NEW_TEST_CASES"/></b>    
       </td>
       </tr>
       <xsl:call-template name="tg_author_list_info"/>
    </table>
    </xsl:template>
    
    <!-- =================  print generation details info for the auth ============================ -->
    
    <xsl:template name="tg_author_details_info">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="mode"/>
    <xsl:variable name="total_tclasses" 
                 select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)])"/>
    <xsl:variable name="total_tcases" 
                 select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)"/>

    <xsl:if test="($total_tclasses) > 0">
    
    <tr>                 				   
    	<xsl:call-template name="details_table_auth_header">
    		<xsl:with-param name="auth" select="$auth"/>
    		<xsl:with-param name="number" select="$total_tcases"/>
    		<xsl:with-param name="message" select="$RES_PARAMETER_NEW_TEST_CASES"/>    		    		
    		<xsl:with-param name="anchor" select="concat('tg_',$authid)"/>
   	  	</xsl:call-template>
    </tr>
    </xsl:if>
    
    <xsl:if test="($mode = 'single') and (not($total_tclasses > 0))">
	    <tr>
	        <td align="center" colspan="3"><xsl:value-of select="$RES_PARAMETER_NO_TEST_CASES_GENERATED"/></td>
	    </tr>            
    </xsl:if>

	<tr>
    <td aligh="right" colspan="3" >
   	<table class="doubleborder" bordercolor="{$cs_bdrcolor}" aligh="center" width="100%" rules="none" cellpadding='0' cellspacing='0'>
   	<xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">80% 10% 10%</xsl:attribute>
     </xsl:if>   	
    <xsl:if test="($total_tclasses) > 0">
    <xsl:for-each select="/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]">
    <xsl:variable name="tclass_name" select="@unitTestType"/>
    <xsl:variable name="tcases" select="count(TestCaseList/TestCase)"/>
    <xsl:variable name="clName" select="@testedType"/>
    <!-- TODO xsl:variable name="project_name" select="../@name"/-->

    <tr>
    <td>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <!-- TODO xsl:value-of select="($project_name)"/> /  -->
    <xsl:value-of select="($clName)"/> 
    <xsl:if test="string-length($tclass_name) > 0">
    / <b><xsl:value-of select="($tclass_name)"/></b>
    </xsl:if>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        [<xsl:value-of select="($tcases)"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:if test="($tcases) = 1"><xsl:value-of
        select="$RES_PARAMETER_TEST_CASE_LOWERCASE"/></xsl:if><xsl:if test="not(($tcases) = 1)"><xsl:value-of select="$RES_PARAMETER_TEST_CASES_LOWERCASE"/></xsl:if>]
        
    </td>
    </tr>
        
    </xsl:for-each>
    </xsl:if>    
    </table>
    </td>
    </tr>
    <xsl:if test="($mode = 'single') or ($mode = 'summary' and ($total_tclasses > 0))">
    <tr>
    <td colspan="3"><br/></td>
    </tr>
    </xsl:if>
    </xsl:template>
   
    <!-- =================  print generation details info for each auth ============================ -->
    
    <xsl:template name="tg_details_info">
        <xsl:for-each select="/ResultsSession/Authors/Author">
        
            <xsl:call-template name="tg_author_details_info">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
                <xsl:with-param name="mode">summary</xsl:with-param>
            </xsl:call-template>
            
       </xsl:for-each>        
    </xsl:template>    
	
	
	
	
	
	
	
	
    <!--xsl:include href="res_execution.xsl" /-->
	<!-- =================  print execution menu ============================ -->
    
    <xsl:template name="display_execution_menu">
	<xsl:param name="auth"/>
    
    <xsl:variable name="href" saxon:assignable="yes">#te</xsl:variable>
    <xsl:if test="$auth">
    	<saxon:assign name="href" select="concat('#tet_',$auth)"/>    	
    </xsl:if>
               
    <xsl:if test="($execution) > 0">
    	<xsl:call-template name="display_linked_menu_item">
	        <xsl:with-param name="text" select="$RES_PARAMETER_TEST_EXECUTION" />
	        <xsl:with-param name="link" select="$href" />
        </xsl:call-template>               
    </xsl:if>

    </xsl:template>

    <!-- =================  print execution ============================ -->
    
    <xsl:template name="display_execution">

    <!-- print test execution header -->
    <xsl:if test="($execution) > 0">
       <br/>
       <xsl:call-template name="exec_header"/>

       <xsl:if test="($generate_graphs = 'true')">
          <xsl:if test="($exec_tc_history) > 0">
             <br/>
             <xsl:call-template name="generate_graph">
                <xsl:with-param name="graph" select="/ResultsSession/Exec/History/Graph[@id=$exec_testcases_graph_id]"/>
                <xsl:with-param name="img_name" select="concat('unit_exc_tc_',$org_time)"/>
             </xsl:call-template>
          </xsl:if>
          <xsl:if test="($exec_history) > 0">
             <br/>
             <xsl:call-template name="generate_graph">
                <xsl:with-param name="graph" select="/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]"/>
                <xsl:with-param name="img_name" select="concat('unit_exc_',$org_time)"/>
             </xsl:call-template>    
          </xsl:if>
       </xsl:if>
    
    <br/>
        
    <xsl:call-template name="exec_summary"/>
    <br/>
    <xsl:if test="($exec_errors_nmb) > 0">
    <xsl:call-template name="exec_errors_summary"/>     
    <br/>
    </xsl:if>    

    <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
    <!-- print execution coverage section -->
    
    <xsl:if test="($exec_cvg) > 0">
       <xsl:call-template name="te_coverage_header"/>    
       <xsl:if test="($generate_graphs = 'true') and ($exec_cvg_history) > 0">
          <br/>
          <xsl:call-template name="generate_graph">
             <xsl:with-param name="graph" select="/ResultsSession/Exec/Coverage/History/Graph[@id=$exec_cvg_graph_id]"/>
             <xsl:with-param name="img_name" select="concat('unit_cvg_',$org_time)"/>
          </xsl:call-template>
          <br/>
       </xsl:if>
       <xsl:call-template name="exec_coverage_summary"/>
       <br/>
    </xsl:if>

    <xsl:if test="($authors_details) = 'true'">
       <br/>
       <xsl:call-template name="te_authors_summary"/>
       
       <!-- print test execution error details for each auth -->
    
       <xsl:if test="($dev_errors) = 'true'">
          <br/>
          <table width='{$width}' border='0' bordercolor='{$exec_bcolor}' cellpadding='0' cellspacing='0'>
             <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
             </xsl:if>
             <xsl:call-template name="exec_details"/>
          </table>
       </xsl:if>
    </xsl:if>
          
    <xsl:if test="($contexts_details) = 'true'">
        <br/>
        <xsl:call-template name="executed_tests_details"/>
    </xsl:if>
    </xsl:if>
    </xsl:if>
    </xsl:template>        
        
    <!-- =================  print execution author details ============================ -->
    
    <xsl:template name="execution_author_details_info">
        <xsl:param name="auth"/>
        <xsl:param name="authid"/>
        <xsl:param name="authidx"/>
        <xsl:param name="author_exec_errors"/>
        <xsl:param name="author_exec_urgent_errors"/>

    <xsl:variable name="author_exc_history" select="count(/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author[@name = $auth]/X)"/>

    <!-- unit history graph -->
    <xsl:if test="($generate_graphs = 'true') and ($author_exc_history) > 0">
    <xsl:call-template name="generate_graph">
       <xsl:with-param name="graph" select="/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]"/>
       <xsl:with-param name="auth" select="$auth"/>
       <xsl:with-param name="img_name" select="concat('unit_exc_',$authid,'_',$org_time)"/>
    </xsl:call-template>
    <br/>
    </xsl:if>
    <!-- unit execution legend -->
    <table width='{$width}' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>

    <xsl:if test="($show_recommended) > 0">
	    <tr>
	    <td align="left">
	    <xsl:if test="($author_exec_urgent_errors) > 0">
	        <a class="black_link" href="#te_urg_{$authid}"><b><xsl:value-of select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH"/></b></a>:
	    </xsl:if>
	    <xsl:if test="not(($author_exec_urgent_errors) > 0)">
	        <b><xsl:value-of select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH"/></b>:
	    </xsl:if>
	    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	    <xsl:value-of select="($author_exec_urgent_errors)"/>
	    </td>
	    </tr>
	    
	    <!-- push .... -->
	    <tr>
	    <td align="left">
	    <xsl:call-template name="import_errs"/>
	    </td>
	    </tr>
    </xsl:if>
    <tr>
    <td align="left">
    
    <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b>:
    <!-- total tasks -->    
    <xsl:value-of select="($author_exec_errors)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="($report_type=$email_report) or ($author_exec_errors = $author_exec_urgent_errors)">
        <b><xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/></b>
    </xsl:if>
    <xsl:if test="($author_exec_errors > $author_exec_urgent_errors) and not($report_type=$email_report)">
        <a class="black_link" href="#te_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/></b></a>
    </xsl:if>

    <!-- delta total -->
    <xsl:if test="count(/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author) > 0">
    ,<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:call-template name="format_author_total_delta">
        <xsl:with-param name="delta" select="/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author[@name=($auth)]/Delta"/>
    </xsl:call-template>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <b><xsl:value-of select="$RES_PARAMETER_DELTA_TOTAL"/></b>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    
    </td>
    </tr>
        
    <xsl:if test="($show_recommended > 0)">
       <xsl:variable name="old_goals" select="count(/ResultsSession/Exec/Goals/Goal)"/>
       <tr>
       <td align="left">
          <b><xsl:value-of select="$RES_PARAMETER_GOAL"/></b>:
          <xsl:if test="$old_goals > 0">
            <xsl:call-template name="print_execution_goals_data"/>
          </xsl:if>
          <xsl:if test="$goals > 0">
            <xsl:call-template name="print_goals">
                <xsl:with-param name="violationsList" select="/ResultsSession/Exec/ExecViols/*[@auth=($auth)]"/>
            </xsl:call-template>
          </xsl:if>
       </td>
       </tr>
    </xsl:if>
    </table>
    <br/>
    
    <!-- test execution recommended summary -->
    <xsl:variable name="summary_errors" select="count(/ResultsSession/Exec/Summary/Total/CategoryErrors/SubCategoryErrors)"/>
    <xsl:if test="($summary_errors > 0) and ($author_exec_urgent_errors > 0) and ($show_recommended > 0)">
    <xsl:call-template name="te_author_errors_summary">
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authidx" select="($authidx)"/>
    <xsl:with-param name="urgent">true</xsl:with-param>
    </xsl:call-template>
    <br/>
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="exec_author_details">
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authid" select="($authid)"/>
    <xsl:with-param name="mode">single</xsl:with-param>
    <xsl:with-param name="urgent">true</xsl:with-param>
    </xsl:call-template>
    </table>
    </xsl:if>

    <!-- test execution total summary -->
    <xsl:if test="not($show_recommended > 0) or (($summary_errors > 0) and ($author_exec_errors > $author_exec_urgent_errors) and not($report_type=$email_report))">
    <xsl:call-template name="te_author_errors_summary">
       <xsl:with-param name="auth" select="($auth)"/>
       <xsl:with-param name="authidx" select="($authidx)"/>
    </xsl:call-template>
    <br/>
    </xsl:if>
    <xsl:if test="not($show_recommended > 0) or ((($author_exec_errors > $author_exec_urgent_errors) or not($author_exec_urgent_errors > 0)) and not($report_type=$email_report))">
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="exec_author_details">
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="authid" select="($authid)"/>
    <xsl:with-param name="mode">single</xsl:with-param>
    </xsl:call-template>
    </table>
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print execution goals data ============================ -->

    <xsl:template name="print_execution_goals_data">

        <xsl:variable name="goal_desc_none" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="goal_desc_all" saxon:assignable="yes"></xsl:variable>
        <xsl:variable name="goal_desc_suggest" saxon:assignable="yes"></xsl:variable>
    
        <xsl:for-each select="/ResultsSession/Exec/Goals/Goal">
        
            <xsl:sort select="@type"/>
            <xsl:variable name="exec_goal_mode" select="@mode"/>
            <xsl:variable name="exec_goal_date" select="@date"/>
            <xsl:variable name="exec_goal_happy" select="@happy"/>
            <xsl:variable name="exec_goal_happy_only" select="@onlyHappy"/>
            <xsl:variable name="exec_goal_name" select="@name"/>

            <!-- DON'T PERFORM TASKS -->
            <xsl:if test="($exec_goal_mode) = '0'">
                <xsl:if test="string-length($goal_desc_none) > 0"><saxon:assign name="goal_desc_none"> <xsl:value-of select="concat($goal_desc_none,', ')"/> </saxon:assign></xsl:if>
                <saxon:assign name="goal_desc_none"> <xsl:value-of select="concat($goal_desc_none,$exec_goal_name)"/> </saxon:assign>
            </xsl:if>
            <!-- ALL TASKS -->
            <xsl:if test="($exec_goal_mode) = '1'">
                <xsl:if test="string-length($goal_desc_all) > 0"><saxon:assign name="goal_desc_all"> <xsl:value-of select="concat($goal_desc_all,', ')"/> </saxon:assign></xsl:if>
                <saxon:assign name="goal_desc_all"> <xsl:value-of select="concat($goal_desc_all,$exec_goal_name)"/> </saxon:assign>
            </xsl:if>    
            <!-- SUGGEST TASKS -->
            <xsl:if test="($exec_goal_mode) = '2'">
                <xsl:if test="string-length($goal_desc_suggest) > 0"><saxon:assign name="goal_desc_suggest"> <xsl:value-of select="concat($goal_desc_suggest,', ')"/> </saxon:assign></xsl:if>
                <xsl:if test="not($exec_goal_happy = '0')">
                    <saxon:assign name="goal_desc_suggest" select="concat($goal_desc_suggest,$RES_PARAMETER_GOAL_NO_MORE_THAN,' &lt;b&gt;',$exec_goal_happy,'&lt;/b&gt; ',$exec_goal_name)"/>
                </xsl:if>
                <xsl:if test="$exec_goal_happy = '0'">
                    <saxon:assign name="goal_desc_suggest" select="concat($goal_desc_suggest,$RES_PARAMETER_GOAL_NO,' ',$exec_goal_name)"/>
                </xsl:if>
                <xsl:if test="not($exec_goal_happy_only = 'true') and string-length($exec_goal_date) > 0">
                    <saxon:assign name="goal_desc_suggest" select="concat($goal_desc_suggest,' ',$RES_PARAMETER_GOAL_BY,' &lt;b&gt;',$exec_goal_date,'&lt;/b&gt;')"/>
                </xsl:if>       
            </xsl:if>
                
        </xsl:for-each> 
     
        <xsl:variable name="goal_desc" saxon:assignable="yes"></xsl:variable>
        <xsl:if test="string-length($goal_desc_all) > 0">
            <saxon:assign name="goal_desc"> <xsl:value-of select="concat($RES_PARAMETER_ACCOMPLISH_ALL,' ',$goal_desc_all)"/> </saxon:assign>
        </xsl:if>   
        <xsl:if test="string-length($goal_desc_none) > 0">
            <xsl:if test="string-length($goal_desc) > 0"><saxon:assign name="goal_desc"> <xsl:value-of select="concat($goal_desc,', ')"/> </saxon:assign></xsl:if>
                <saxon:assign name="goal_desc"> <xsl:value-of select="concat($goal_desc,$RES_PARAMETER_DONT_PERFORM,' ',$goal_desc_none)"/> </saxon:assign>
            </xsl:if>   
            <xsl:if test="string-length($goal_desc_suggest) > 0">
            <xsl:if test="string-length($goal_desc) > 0"><saxon:assign name="goal_desc"> <xsl:value-of select="concat($goal_desc,', ')"/> </saxon:assign></xsl:if>
                <saxon:assign name="goal_desc"> <xsl:value-of select="concat($goal_desc,$goal_desc_suggest)"/> </saxon:assign>
            </xsl:if>   
        <xsl:if test="not(string-length($goal_desc) > 0)">
            <saxon:assign name="goal_desc"> <xsl:value-of select="$RES_PARAMETER_ACCOMPLISH_ALL_TASKS"/> </saxon:assign>
        </xsl:if>   
        <xsl:value-of select="($goal_desc)" disable-output-escaping="yes"/>
    
    </xsl:template>
    
    <!-- =================  print execution summary errors ============================ -->
    
    <xsl:template name="exec_summary">

    <xsl:variable name="tasks_type_count" select="count(/ResultsSession/Exec/Categories/Category)"/>

    <xsl:variable name="prj_with_error" select="count(/ResultsSession/Exec/Summary/Projects/Project/@err)"/>  
    <xsl:variable name="error_mode_enabled" saxon:assignable="yes">false</xsl:variable>
    <xsl:variable name="exec_test_colspan" saxon:assignable="yes">3</xsl:variable>
    <xsl:if test="($prj_with_error) > '0'">
       <saxon:assign name="error_mode_enabled">true</saxon:assign>
       <saxon:assign name="exec_test_colspan">4</saxon:assign>
    </xsl:if>

    <table width='{$width}' border='0' bordercolor="{$exec_bdrcolor}" cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr valign="top">
    <td width="80%">
    <table class="singleborder" width='100%' bordercolor="{$exec_bdrcolor}" cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 3">
                <xsl:attribute name="cols">40% 20% 20% 20%</xsl:attribute>
            </xsl:if>                                          
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 4">
                <xsl:attribute name="cols">40% 21% 13% 13% 13%</xsl:attribute>
            </xsl:if>
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 5">
                <xsl:attribute name="cols">40% 15% 15% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 6">
                <xsl:attribute name="cols">40% 10% 10% 10% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 7">
                <xsl:attribute name="cols">30% 10% 10% 10% 10% 10% 10% 10%</xsl:attribute>
            </xsl:if>
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 8">
                <xsl:attribute name="cols">30% 9% 9% 9% 9% 9% 8% 9% 8%</xsl:attribute>
            </xsl:if>
            <xsl:if test="($tasks_type_count + $exec_test_colspan) = 9">
                <xsl:attribute name="cols">30% 8% 8% 8% 8% 8% 8% 7% 8% 7%</xsl:attribute>
            </xsl:if>
        </xsl:if>
        
    <tr>
    <td class="singleborder" width="40%" rowspan='2' align='center' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_TEST_PROJECT_NAME"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><br/></td>
    <xsl:if test="($tasks_type_count) > 0">
    <td class="singleborder" align='center' colspan='{$tasks_type_count}' bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><br/></td>
    </xsl:if>
    <td class="singleborder" align='center' colspan="{$exec_test_colspan}" bgcolor="{$exec_bcolor}">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_EXECUTED_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><br/></td>
    </tr>
    
    <tr>    
       <xsl:for-each select="/ResultsSession/Exec/Categories/Category">
          <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="@label0"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><br/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="@label1"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          </td>
       </xsl:for-each>
       
       <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_PASSED_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
       <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_FAILED_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
       <xsl:if test="($error_mode_enabled = 'true')">           
         <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_ERROR_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          </td>
       </xsl:if>
       <td class="singleborder" align='center' bgcolor="{$exec_bcolor}">
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_TOTAL_TEST_CASES"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
    </tr>
    
    <xsl:variable name="total_time" select="/ResultsSession/Exec/@time"/>
    
    <xsl:variable name="total_test_cases" select="sum(/ResultsSession/Exec/Summary/Projects/Project/@testCases)"/>
    <xsl:variable name="total_pass_test_cases" select="sum(/ResultsSession/Exec/Summary/Projects/Project/@pass)"/>
    <xsl:variable name="total_fail_test_cases" select="sum(/ResultsSession/Exec/Summary/Projects/Project/@fail)"/>
    <xsl:variable name="total_err_test_cases" select="sum(/ResultsSession/Exec/Summary/Projects/Project/@err)"/>

    <xsl:for-each select="/ResultsSession/Exec/Summary/Projects/Project">
       <xsl:variable name="project_name" select="@name"/>
       <xsl:variable name="currProject" select="."/>
    
       <tr>
       <!-- project name -->
       <td class="singleborder" align="left"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($project_name)"/></td>
       
       <xsl:for-each select="/ResultsSession/Exec/Categories/Category">

          <xsl:variable name="currCategory" select="@id"/>
          <xsl:variable name="currCategoryErrorsCount" select="sum($currProject/ProjectErrors[@cat=$currCategory]/@count)"/>
          <td class="singleborder" align="right">  
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($currCategoryErrorsCount)"/> 
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          </td> 
       </xsl:for-each>
       
       <!-- passed test cases -->
       <td class="singleborder" align="right">  
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <xsl:value-of select="@pass"/>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
       <!-- failed test cases -->
       <td class="singleborder" align="right">  
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <xsl:value-of select="@fail"/>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>

       <xsl:if test="($error_mode_enabled = 'true')">           
          <!-- error test cases -->
          <td class="singleborder" align="right">  
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="@err"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          </td>
       </xsl:if>
       
       <!-- test cases -->
       <td class="singleborder" align="right">  
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <xsl:value-of select="@testCases"/> 
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
       </tr>
    </xsl:for-each>
    
    <tr>
    <td class="singleborder" align="left">
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <b><xsl:value-of select="$RES_PARAMETER_TOTAL"/></b> [<xsl:value-of select="($total_time)"/>]
    </td>
    <xsl:for-each select="/ResultsSession/Exec/Categories/Category">

       <xsl:variable name="currCategory" select="@id"/>
       <xsl:variable name="currCategoryErrorsCount" select="sum(/ResultsSession/Exec/Summary/Projects/Project/ProjectErrors[@cat=$currCategory]/@count)"/>
       <td class="singleborder" align="right">  
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <xsl:value-of select="($currCategoryErrorsCount)"/> 
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td> 
    </xsl:for-each>
    
    <!-- total passed test cases -->
    <td class="singleborder" align="right">  
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <b><xsl:value-of select="($total_pass_test_cases)"/></b> 
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    <!-- total failed test cases -->
    <td class="singleborder" align="right">  
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <b><xsl:value-of select="($total_fail_test_cases)"/></b>
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    
    <xsl:if test="($error_mode_enabled = 'true')">           
       <!-- total errror test cases -->
       <td class="singleborder" align="right">  
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <b><xsl:value-of select="($total_err_test_cases)"/></b>
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       </td>
    </xsl:if>
    
    <!-- total test cases -->
    <td class="singleborder" align="right">  
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
       <b><xsl:value-of select="($total_test_cases)"/></b> 
       <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    </tr>
    
    </table>
    </td>   
    </tr>    
    <tr>
    <td width="80%" align="left">
    <table width='100%' border='0' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">           
            <xsl:attribute name="cols">10% 90%</xsl:attribute>            
        </xsl:if>
    <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
    <tr>
    <td colspan='2'>
    <br/>
    
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_LEGEND"/></b>
    <br/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </tr>
    <tr><td nowrap="nowrap"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td><td>
    <table width='100%' border='0' cellpadding='2' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">35% 5% 60%</xsl:attribute>
        </xsl:if>
    <tr valign="top">    
    <td nowrap="nowrap"><b><xsl:value-of select="$RES_PARAMETER_TEST_PROJECT_NAME"/></b><br/></td>
    <td>-</td>
    <td><xsl:value-of select="$RES_PARAMETER_TEST_PROJECT_NAME_DESC"/><br/></td>
    </tr>
    
    <xsl:for-each select="/ResultsSession/Exec/Categories/Category">
       <xsl:if test="string-length(@desc)> 0">
       <tr valign="top">
          <td nowrap="nowrap"><b><xsl:value-of select="@label"/></b><br/></td>
          <td>-</td>
          <td><xsl:value-of select="@desc"/><br/></td>
       </tr>
       </xsl:if>
    </xsl:for-each>
    
    </table>
    </td></tr> 
	</xsl:if>  
    </table>
    </td>
    </tr>
    
    <!-- display leak bytes -->
    
    <xsl:variable name="leak_bytes" select="sum(/ResultsSession/Exec/ExecViols/InsureViol[@cat=$subCategoryId_LeakSummary]/@lBytes)"/>    
    <xsl:if test="($leak_bytes) > 0">	   
    <tr>
    <td><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></td>
    </tr>
    <tr>
    <td>
    <table class="singleborder" width='100%' bordercolor="{$exec_bdrcolor}" cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">34% 33% 33%</xsl:attribute>
        </xsl:if>
    <tr>
    <td class="singleborder" align='center' bgcolor="{$exec_bcolor}" colspan='3'>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_MEMORY_LEAK_SUMMARY"/></b><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><br/></td>
    </tr>
    <tr>
    <td class="singleborder" align='center' width="34%" bgcolor="{$exec_bcolor}"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b>PID</b></td>
    <td class="singleborder" align='center' width="33%" bgcolor="{$exec_bcolor}"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b>Amount</b></td>
    <td class="singleborder" align='center' width="33%" bgcolor="{$exec_bcolor}"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b>Chunks</b></td>
    </tr>
    <xsl:for-each select="saxon:distinct(/ResultsSession/Exec/ExecViols/InsureViol/@pid)">
    <xsl:variable name="runtimePid" select="."/>
    <xsl:variable name="leakBytes" select="sum(/ResultsSession/Exec/ExecViols/InsureViol[@pid=$runtimePid]/@lBytes)"/>
    <xsl:variable name="leakChunks" select="sum(/ResultsSession/Exec/ExecViols/InsureViol[@pid=$runtimePid]/@lChunks)"/>
    <xsl:variable name="leakKbytes" select="round(($leakBytes) div 1024)"/>
    <xsl:if test="($leakBytes) > 0">	   
    <tr>
    <td class="singleborder" width="34%"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><xsl:value-of select="$runtimePid"/></td>
    <td class="singleborder" align="right" width="33%">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($leakBytes)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    bytes
    <xsl:if test="($leakKbytes) > 0">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    (<xsl:value-of select="($leakKbytes)"/>K)
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    </td>
    <td class="singleborder" align="right" width="33%">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($leakChunks)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>
    </tr>
    </xsl:if>
    </xsl:for-each>
    </table>
    </td>
    </tr>
    </xsl:if>	    
    </table>
    </xsl:template>

    <!-- =================  te_summary_title ============================ -->
    
    <xsl:template name="te_summary_title">
    <xsl:param name="urgent"/>
    <tr>
    <td>
    <table class="header" width="100%" border="0" cellpadding="0" cellspacing="0">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td align='center'>
    <xsl:if test="not($urgent = 'true')">
        <div class="small_header"><xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_TOTAL"/></div>
    </xsl:if>
    <xsl:if test="($urgent = 'true')">
        <div class="small_header"><xsl:value-of select="$RES_PARAMETER_DISTRIBUTION_RECOMMENDED"/></div>
    </xsl:if>
    </td>
    </tr>
    </table>
    </td>
    </tr>
    </xsl:template>
    
    <!-- =================  print test execution error summary ============================ -->
    
    <xsl:template name="te_error">
    <xsl:param name="name"/>
    <xsl:param name="total"/>
    <xsl:param name="level"/>
    <xsl:if test="($total) &gt; 0">
    <tr>
    <td>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="($level = '2') or ($level = '3')">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    <xsl:if test="($level = '3')">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    [<b><xsl:value-of select="($total)"/></b>]
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="($level = '1') or ($level = '2')">
    <b><xsl:value-of select="($name)"/></b>
    </xsl:if>
    <xsl:if test="$level = '3'">
    <xsl:value-of select="($name)"/>
    </xsl:if>
    </td>
    </tr>
    </xsl:if>
    </xsl:template>
    
    <!-- =================  te_error_summary  ============================ -->
    
    <xsl:template name="te_error_summary">

    <xsl:for-each select="/ResultsSession/Exec/Categories/Category">
       <xsl:variable name="currCategory" select="@id"/>
       <xsl:variable name="currCategoryErrorsCount" select="sum(/ResultsSession/Exec/Summary/Total/CategoryErrors[@cat=$currCategory]/@count)"/>
       <xsl:if test="($currCategoryErrorsCount) > 0">
       
          <xsl:call-template name="te_error">
             <xsl:with-param name="name"><xsl:value-of select="@name"/></xsl:with-param>
             <xsl:with-param name="total" select="$currCategoryErrorsCount"/>
             <xsl:with-param name="level">1</xsl:with-param>
          </xsl:call-template>
          
          <xsl:for-each select="./SubCategory">
             <xsl:variable name="currSubCategory" select="@id"/>
             <xsl:variable name="currSubCategoryErrorsCount" select="sum(/ResultsSession/Exec/Summary/Total/CategoryErrors/SubCategoryErrors[@subCat=$currSubCategory]/@count)"/>
             <xsl:call-template name="te_subcategory_summary">
                <xsl:with-param name="category_name"><xsl:value-of select="@name"/></xsl:with-param>
                <xsl:with-param name="cat"><xsl:value-of select="@id"/></xsl:with-param>
                <xsl:with-param name="total" select="($currSubCategoryErrorsCount)"/>
             </xsl:call-template>
          </xsl:for-each>
          
       </xsl:if>
    </xsl:for-each>

    </xsl:template>
    
    <!-- =================  te_subcategory_summary  ============================ -->
    
    <xsl:template name="te_subcategory_summary">
    <xsl:param name="cat"/>
    <xsl:param name="category_name"/>
    <xsl:param name="total"/>
    <xsl:if test="($total) > 0">
    <xsl:call-template name="te_error">
    <xsl:with-param name="name" select="$category_name"/>
    <xsl:with-param name="total" select="($total)"/>
    <xsl:with-param name="level">2</xsl:with-param>
    </xsl:call-template>
    <xsl:for-each select="/ResultsSession/Exec/Summary/Total/CategoryErrors/SubCategoryErrors[@subCat=$cat]/TypeErrors">
    <xsl:call-template name="te_error">
    <xsl:with-param name="name" select="@name"/>
    <xsl:with-param name="total" select="@count"/>
    <xsl:with-param name="level">3</xsl:with-param>
    </xsl:call-template>
    </xsl:for-each>
    </xsl:if>
    </xsl:template>
    
    <!-- =================  te_errors_summary  ============================ -->
    
    <xsl:template name="te_errors_summary">
    <table width='100%' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="te_summary_title"/>
    <tr>
    <td align="left">
    <table width='100%' class="doubleborder" bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0' rules="none">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="te_error_summary"/>
    </table>
    </td>
    </tr>
    </table>
    </xsl:template>
    
    <!-- ================= execution errors summary ============================ -->
    
    <xsl:template name="exec_errors_summary">
    <xsl:variable name="summary_errors" select="count(/ResultsSession/Exec/Summary/Projects/Project/ProjectErrors)"/>
    <xsl:if test="($summary_errors) > 0">
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td>
    <xsl:call-template name="te_errors_summary"/>
    </td>
    </tr>
    </table>
    </xsl:if>
    </xsl:template>

    <!-- =================  print execution auth info ============================ -->
    
    <xsl:template name="exec_author_info">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>

    <xsl:variable name="author_cs_violations" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
    <xsl:variable name="author_cs_supp" 
        select="sum(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)]/@suppCount)"/>
    <xsl:variable name="author_tcases" 
        select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)"/>
    <xsl:variable name="author_exec_violations" 
	    select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth)])"/>
    <xsl:variable name="enable_supp" saxon:assignable="yes">0</xsl:variable>
    <xsl:if test="($suppr_msgs = 'true') and (($author_cs_supp) > 0)">
    <saxon:assign name="enable_supp">1</saxon:assign>
    </xsl:if>
    <xsl:variable name="author_all_tasks" select="($author_cs_violations) + ($author_tcases) + ($author_exec_violations) + ($enable_supp)"/>    
    <xsl:variable name="author_exec_recommended_violations" 
                 select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth) and @urgent='true'])"/>
    <tr>
    <td class="singleborder" align="left">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>

    <xsl:variable name="link_class" saxon:assignable="yes">blue_link</xsl:variable>
    <xsl:variable name="font_class" saxon:assignable="yes">blue</xsl:variable>
       
    <xsl:if test="($author_exec_recommended_violations = 0)">
    <saxon:assign name="link_class">green_link</saxon:assign>
    <saxon:assign name="font_class">green</saxon:assign>
    </xsl:if>

    <xsl:call-template name="exec_author_link">
        <xsl:with-param name="auth" select="($auth)"/>
        <xsl:with-param name="authid" select="($authid)"/>
	<xsl:with-param name="link_class" select="($link_class)"/>
	<xsl:with-param name="font_class" select="($font_class)"/>
	<xsl:with-param name="has_tasks" select="boolean(($author_all_tasks) > 0)"/>
    </xsl:call-template>

    </td>
    <xsl:if test="count(/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author) > 0">
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    
    <xsl:call-template name="format_author_total_delta">
        <xsl:with-param name="delta" select="/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author[@name=($auth)]/Delta"/>
    </xsl:call-template>
    
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    </xsl:if>
    <td class="singleborder" align="right">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($author_exec_violations)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </td>   
    <xsl:if test="$show_recommended > 0">
        <td class="singleborder" align="right">
	    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	    <xsl:value-of select="($author_exec_recommended_violations)"/>
	    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	    </td>   
    </xsl:if>
    </tr>
    <!-- TODO remove? /xsl:if -->
    </xsl:template>
    
    <!-- =================  print execution auth link ============================ -->

    <xsl:template name="exec_author_link">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="link_class"/>
    <xsl:param name="font_class"/>
    <xsl:param name="has_tasks"/>

    <xsl:if test="($has_tasks='true')">

    <xsl:if test="(($dev_reports) = 'true') and (not(($report_type) = ($email_report)) or ($report_format_mode='pdf'))">
    <xsl:variable name="author_html" select="concat($dev_reports_prefix,$authid,'.html#tet_',$authid)"/>
    <xsl:variable name="href" saxon:assignable="yes" select="concat('javascript:openWin(',$qt,$author_html,$qt,')')"/>
    <xsl:if test="($report_type) = ($tcm_report)">
       <xsl:variable name="dev_rep_name" select="concat($dev_reports_prefix,$authid,'.html')"/>
       <saxon:assign name="href" select="concat('javascript:openDevReport(',$qt,$dev_rep_name,$qt,')')"/>
    </xsl:if>
    <xsl:call-template name="standard_link_ref">
    <xsl:with-param name="href" select="($href)"/>
    <xsl:with-param name="label" select="($auth)"/>
    <xsl:with-param name="class" select="($link_class)"/>
    </xsl:call-template>
    </xsl:if>

        <xsl:if test="(($dev_errors) = 'true') and ((($dev_reports) = 'false') or ((($report_type) = ($email_report)) and not($report_format_mode='pdf')))">
    <a class="{$link_class}" href="#te_{$authid}">
    <xsl:value-of select="($auth)"/>
    </a>
    </xsl:if>

     <xsl:if test="(($dev_errors) = 'false') and (($dev_reports = 'false') or ((($report_type) = ($email_report)) and not($report_format_mode='pdf')))">
    <font class="{$font_class}">
    <xsl:value-of select="($auth)"/>
    </font>
    </xsl:if>
    </xsl:if>
    <xsl:if test="not($has_tasks='true')">
    <font class="{$font_class}">
    <xsl:value-of select="($auth)"/>
    </font>
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print execution auth list ============================ -->
    
    <xsl:template name="exec_author_list">    
        <xsl:for-each select="/ResultsSession/Authors/Author">
        
            <xsl:call-template name="exec_author_info">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
            </xsl:call-template>
            
       </xsl:for-each> 
    </xsl:template>
    
    <!-- =================  te_authors_summary ============================ -->
    
    <xsl:template name="te_authors_summary">
    
    <xsl:variable name="author_exec_tasks_history" select="count(/ResultsSession/Exec/History/Graph[@id=$exec_tasks_graph_id]/Authors/Author)"/>
    
    <xsl:call-template name="authors_header"/>
    
    <table align="center" class="singleborder" width='{$authors_width}' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:if test="$author_exec_tasks_history > 0">
            <xsl:attribute name="cols">52% 16% 16% 16%</xsl:attribute>
        </xsl:if>
        <xsl:if test="$author_exec_tasks_history = 0">
            <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>            
        </xsl:if>
        
    </xsl:if>
    <tr align="center"  bgcolor="{$exec_bcolor}">
    <td class="singleborder" width="60%" align="center">
        <b><xsl:value-of select="$RES_PARAMETER_AUTHOR"/></b>
        <xsl:if test="$show_recommended > 0">  
        <br/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if> 
    </td>
    <td class="singleborder" align='center'>
        <xsl:if test="$author_exec_tasks_history > 0">
            <xsl:attribute name="colspan">3</xsl:attribute>
        </xsl:if>
        <xsl:if test="$author_exec_tasks_history = 0">
            <xsl:attribute name="colspan">2</xsl:attribute>            
        </xsl:if>
        <b><xsl:value-of select="$RES_PARAMETER_TASKS"/></b><br/>
    
    <xsl:if test="$author_exec_tasks_history > 0">
        <xsl:value-of select="$RES_PARAMETER_DELTA_TOTAL"/>/
    </xsl:if>
    <xsl:if test="$show_recommended > 0">
        <xsl:value-of select="$RES_PARAMETER_TOTAL_RECOMMENDED_NO_INITIAL_SLASH"/>
    </xsl:if>
    </td>
    </tr>
    <xsl:call-template name="exec_author_list"/>
    </table>
    </xsl:template>
    
    <!-- =================  print stack trace ============================ -->
        
    <xsl:template name="stack_trace">
    <xsl:variable name="top_thr" saxon:assignable="yes">true</xsl:variable>
    <xsl:for-each select="Thr/ThrPart">
    <xsl:sort select="position()" data-type="number" order="descending"/>
    <xsl:if test="not(($top_thr) = 'true')">
    <tr>
    <td colspan="2">
        <xsl:value-of select="$RES_PARAMETER_CAUSED_BY"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="@prnMsg"/>
    </td>
    </tr>
    <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
    </xsl:if>
    <xsl:if test="($top_thr) = 'true'">
    <saxon:assign name="top_thr">false</saxon:assign>
    </xsl:if>
    <xsl:for-each select="Trace">
    <xsl:variable name="clName" select="@clName"/>
    <xsl:variable name="metName" select="@metName"/>
    <xsl:variable name="fileName" select="@fileName"/>
    <xsl:variable name="ln" select="@ln"/>
    <tr><td colspan="3">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="concat('at ',$clName,'.',$metName,'(',$fileName,':',$ln,')')"/>
    </td></tr>
    <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
    </xsl:for-each>
    </xsl:for-each>
    </xsl:template>

    <!-- =================  execution error details ============================ -->
    
    <xsl:template name="exec_error_details">
    <xsl:param name="errorsList"/>
    <xsl:param name="urgent"/>
    <xsl:param name="simpleMode"/>
    <xsl:param name="authorInfo"/>
    
    <xsl:variable name="tmp_file_name" select="empty" saxon:assignable="yes"/>

    <!-- xsl:for-each select="/ResultsSession/Exec/ExecViols/*[@auth=($auth)]"-->
    <xsl:for-each select="$errorsList">
    <xsl:variable name="fileName" select="@resFile" saxon:assignable="yes"/>    
    <xsl:if test="string-length(@locFile) > 0">
        <saxon:assign name="fileName" select="@locFile"/>
    </xsl:if>     
    <xsl:if test="string-length(@uri) > 0">
        <saxon:assign name="fileName" select="@uri"/>
    </xsl:if>     
    
    <xsl:variable name="cat" select="@cat"/>
    <!-- Exclude unverified outcomes? -->
    <!--xsl:if test="not(($cat) = '6') and not(($cat) = '7')"-->
    <xsl:variable name="urgent_err" select="@urgent"/>
    <xsl:if test="($urgent = 'true' and $urgent_err = 'true') or not($urgent = 'true')">
    <xsl:if test="not($tmp_file_name = $fileName)">

    <xsl:variable name="errors_count" saxon:assignable="yes">0</xsl:variable>
    <xsl:if test="not($urgent = 'true')">
    <!-- saxon:assign name="errors_count" select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth) and (@locFile=($fileName) or @uri=($fileName))])"/-->
    <saxon:assign name="errors_count" select="count($errorsList[(@locFile=($fileName) or @uri=($fileName))])"/>
    </xsl:if>
    <xsl:if test="$urgent = 'true'">
    <!-- saxon:assign name="errors_count" select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth) and @urgent='true' and (@locFile=($fileName) or @uri=($fileName))])"/-->
    <saxon:assign name="errors_count" select="count($errorsList[@urgent='true' and (@locFile=($fileName) or @uri=($fileName))])"/>
    </xsl:if>

    <xsl:if test="$simpleMode = 'false'">    
       <tr>          
          <td style="padding-left:5px;padding-right:5px;" colspan="3">
          <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
          <b><xsl:value-of select="($fileName)"/></b>
          [ <b><xsl:value-of select="($errors_count)"/></b> ]
          </td>
       </tr>
    </xsl:if>
    
    </xsl:if>
    <xsl:choose>
    <xsl:when test="string-length(@errTypeId) > 0">
        <xsl:call-template name="insure_error_details">
            <xsl:with-param name="urgent" select="($urgent)"/>
            <xsl:with-param name="simpleMode" select="($simpleMode)"/>                        
        </xsl:call-template>
    </xsl:when>
    <xsl:otherwise>    
    <xsl:variable name="msg" select="Thr/ThrPart[last()]/@prnMsg"/>
    <xsl:variable name="verifBy" select="@verifBy"/>
    <xsl:variable name="testParams" select="@testParams"/>
    <xsl:variable name="testName" select="@testName"/>
    <xsl:variable name="rev" select="@rev"/>
    
    <xsl:if test="$simpleMode = 'false' and string-length($testName) > 0">    
    <tr>
    <td style="padding-left:5px;padding-right:5px;" colspan="3">
        <xsl:value-of select="$RES_PARAMETER_TEST_CASE"/><xsl:value-of select="($testName)"/>
    </td>           
    </tr>      
    </xsl:if>
    
    <xsl:if test="($simpleMode = 'false')">
    <xsl:if test="(($associations = 'true') and (count(./assoc) > 0))">    
		    <tr><td style="padding-left:5px;padding-right:5px;" colspan="3">
        	<xsl:call-template name="associations_line"/>
        	</td></tr>
	</xsl:if>	
    </xsl:if>
    <tr>
    <td style="padding-left:5px;" colspan="2">    
    <xsl:value-of select="($msg)" disable-output-escaping="no"/>
    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="($rev)"/></font>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
    <font class="gray">
        [<xsl:value-of select="/ResultsSession/Exec/Categories/Category/SubCategory[@id=$cat]/@short"/>
        <xsl:if test="string-length($verifBy) > 0"><xsl:value-of select="$RES_PARAMETER_VERIFIED_BY"/>
    <xsl:value-of select="($verifBy)"/>     
    </xsl:if>]
     </font> 
    </td>
    <td style="padding-right:5px;" align="right" valign="top">
    <xsl:if test="$authorInfo = 'true'"> 
    <xsl:variable name="auth" select="@auth"/>
    <xsl:variable name="authid" select="/ResultsSession/Authors/Author[@name=($auth)]/@id"/>
    <xsl:call-template name="exec_author_link">
        <xsl:with-param name="auth" select="$auth"/>
        <xsl:with-param name="authid" select="$authid"/>
        <xsl:with-param name="link_class">gray_link</xsl:with-param>
        <xsl:with-param name="font_class">gray2</xsl:with-param>
        <xsl:with-param name="has_tasks">true</xsl:with-param>
    </xsl:call-template>
    </xsl:if>

    </td>   
    </tr>
    <xsl:if test="string-length($testParams) > 0">
    <tr>
    <xsl:if test="$simpleMode = 'false'">
        <td style="padding-left:5px;padding-right:5px;" colspan="3">
            <xsl:value-of select="$RES_PARAMETER_IMPUTS_OUTPUTS"/> <xsl:value-of select="($testParams)"/>
        </td>
    </xsl:if>
    <xsl:if test="$simpleMode = 'true'">
        <td style="padding-left:5px;padding-right:5px;" colspan="2">
            <xsl:value-of select="$RES_PARAMETER_IMPUTS_OUTPUTS"/> <xsl:value-of select="($testParams)"/>
        </td>
    </xsl:if>    
    </tr>
    </xsl:if>
    <xsl:call-template name="stack_trace"/>
    
    </xsl:otherwise>
    </xsl:choose>
    <saxon:assign name="tmp_file_name" select="$fileName"/>
    </xsl:if>
    <!-- Exclude unverified outcomes? -->
    <!--/xsl:if-->
    <xsl:if test="($urgent = 'true' and $urgent_err = 'true') or not($urgent = 'true')">
       <tr><td colspan="3"><br/></td></tr>
    </xsl:if>
    </xsl:for-each>
    </xsl:template>

    <!-- =================  insure error details ============================ -->
    
    <xsl:template name="insure_error_details">
        <xsl:param name="urgent"/>
        <xsl:param name="simpleMode"/>
    
    <!-- xsl:variable name="fileName" select="@resFile" saxon:assignable="yes"/>    
    <xsl:if test="string-length(@locFile) > 0">
        <saxon:assign name="fileName" select="@locFile"/>
    </xsl:if>     
    <xsl:if test="string-length(@uri) > 0">
        <saxon:assign name="fileName" select="@uri"/>
    </xsl:if-->     
    <xsl:variable name="cat" select="@cat"/>
    <!--xsl:variable name="msg" select="ElDescList/ElDesc/@desc"/-->
    <xsl:variable name="msg" select="@msg"/>
    <xsl:variable name="testName" select="@testName"/>
    <xsl:variable name="urgent_err" select="@urgent"/>
    <xsl:variable name="verifBy" select="@verifBy"/>
    <xsl:variable name="testParams" select="@testParams"/>
    <xsl:variable name="rev" select="@rev"/>
    
    <!-- Exclude unverified outcomes? -->
    <!--xsl:if test="not(($cat) = '6') and not(($cat) = '7')"-->
    <xsl:if test="$simpleMode = 'false' and string-length($testName) > 0">
    <tr>
    <td colspan="3">
        <xsl:value-of select="$RES_PARAMETER_TEST_CASE"/><xsl:value-of select="($testName)"/>
    </td>
    </tr>
    </xsl:if>
    <tr>
    <td colspan="2">
    <xsl:value-of select="($msg)" disable-output-escaping="no"/>
    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <font class="gray"><xsl:value-of select="($rev)"/></font>
        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    <font class="gray">
        [<xsl:value-of select="/ResultsSession/Exec/Categories/Category/SubCategory[@id=$cat]/@short"/>]
     </font> 
    </td>
    <td></td>   
    </tr>
    <xsl:if test="string-length($testParams) > 0">
    <tr>
    <td colspan="3">
        <xsl:value-of select="$RES_PARAMETER_IMPUTS_OUTPUTS"/> <xsl:value-of select="($testParams)"/>
    </td>
    </tr>
    </xsl:if>
    <xsl:call-template name="insure_messages"/>
    <xsl:call-template name="insure_stack_trace"/>
    <xsl:call-template name="insure_alloc_stack_trace">
	    <xsl:with-param name="extra_ident">true</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="insure_dealloc_stack_trace">
	    <xsl:with-param name="extra_ident">true</xsl:with-param>
    </xsl:call-template>
    <xsl:if test="$simpleMode = 'false'">    
    </xsl:if>
    <!-- Exclude unverified outcomes? -->
    <!--/xsl:if-->
    </xsl:template>

    <!-- =================  insure messages ================================================= -->

    <xsl:template name="insure_messages">
    <xsl:for-each select="ElDescList/ElDesc[@ElType='MSG' or @ElType='SRC']">
    <tr>
    <td colspan="2">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="@desc"/>
    </td>
    </tr>  
    <xsl:call-template name="insure_stack_trace">
	    <xsl:with-param name="extra_ident">true</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="insure_alloc_stack_trace">
	    <xsl:with-param name="extra_ident">true</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="insure_dealloc_stack_trace">
	    <xsl:with-param name="extra_ident">true</xsl:with-param>
    </xsl:call-template>
    </xsl:for-each>
    </xsl:template>

    <!-- =================  insure stack trace ============================================== -->

    <xsl:template name="insure_stack_trace">
    <xsl:param name="extra_ident"/>
    <xsl:for-each select="ElDescList/ElDesc[@ElType='ST']">
    <xsl:variable name="line" select="@ln"/>
    <xsl:variable name="fileName" select="@srcRngFile"/>
    <tr>
    <td colspan="3">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="($extra_ident) = 'true'">
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    </xsl:if>
    <xsl:if test="($line &lt; 0) or not(string-length($fileName) > 0)"><xsl:value-of select="concat('at ',@desc)"/></xsl:if>
    <xsl:if test="($line > -1) and (string-length($fileName) > 0)"><xsl:value-of select="concat('at ','.','(',$fileName,':',$line,')')"/></xsl:if>
    </td>
    </tr>  
    </xsl:for-each>
    </xsl:template>
    
    <!-- =================  insure allocation stack trace ============================================== -->

    <xsl:template name="insure_alloc_stack_trace">
    <xsl:param name="extra_ident"/>
    
    <xsl:if test="count(AllocDescList/AllocDesc[@ElType='ST']) > 0">
    	<tr>
    	<td colspan="3">
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="concat($RES_ALLOCATION_STACK_TRACE,':')"/>
    	</td>
    	</tr>
    	<xsl:for-each select="AllocDescList/AllocDesc[@ElType='ST']">
    		<xsl:variable name="line" select="@ln"/>
    		<xsl:variable name="fileName" select="@srcRngFile"/>
    		<tr>
    		<td colspan="3">
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
		    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
		    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:if test="($extra_ident) = 'true'">
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		</xsl:if>
    		<xsl:if test="($line &lt; 0) or not(string-length($fileName) > 0)"><xsl:value-of select="concat('at ',@desc)"/></xsl:if>
    		<xsl:if test="($line > -1) and (string-length($fileName) > 0)"><xsl:value-of select="concat('at ','.','(',$fileName,':',$line,')')"/></xsl:if>
    		</td>
		    </tr>  
    	</xsl:for-each>
    </xsl:if>
    </xsl:template>
    
    <!-- =================  insure deallocation stack trace ============================================== -->

    <xsl:template name="insure_dealloc_stack_trace">
    <xsl:param name="extra_ident"/>
    
    <xsl:if test="count(DeallocDescList/DeallocDesc[@ElType='ST']) > 0">
    	<tr>
    	<td colspan="3">
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	<xsl:value-of select="concat($RES_DEALLOCATION_STACK_TRACE,':')"/>
    	</td>
    	</tr>
    	<xsl:for-each select="DeallocDescList/DeallocDesc[@ElType='ST']">
    		<xsl:variable name="line" select="@ln"/>
    		<xsl:variable name="fileName" select="@srcRngFile"/>
    		<tr>
    		<td colspan="3">
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
		    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
		    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		<xsl:if test="($extra_ident) = 'true'">
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    			<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    		</xsl:if>
    		<xsl:if test="($line &lt; 0) or not(string-length($fileName) > 0)"><xsl:value-of select="concat('at ',@desc)"/></xsl:if>
    		<xsl:if test="($line > -1) and (string-length($fileName) > 0)"><xsl:value-of select="concat('at ','.','(',$fileName,':',$line,')')"/></xsl:if>
    		</td>
		    </tr>  
    	</xsl:for-each>
    </xsl:if>
    </xsl:template>

    <!-- =================  print execution details for the auth ============================ -->
    
    <xsl:template name="exec_author_details">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="mode"/>
    <xsl:param name="urgent"/>
    
    <xsl:variable name="exec_total" select="tmp" saxon:assignable="yes"/>
    <xsl:if test="not($urgent = 'true')">
            <saxon:assign name="exec_total" select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth)])"/>
    </xsl:if>
    <xsl:if test="($urgent = 'true')">
            <saxon:assign name="exec_total" select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth) and @urgent='true'])"/>
    </xsl:if>
    
    <xsl:if test="($exec_total > 0)">                  
    	<xsl:variable name="anchor" saxon:assignable="yes" select="concat('te_urg_',$authid)"/>
	    <xsl:variable name="message" select="$RES_PARAMETER_RECOMMENDED_TASKS_TO_ACCOMPLISH" saxon:assignable="yes"/>    		    	
	    <xsl:if test="not(($urgent) = 'true')">	    
	    	<saxon:assign name="anchor" select="concat('te_',$authid)"/>
	    	<saxon:assign name="message" select="$RES_PARAMETER_TOTAL_TASKS"/>
	    </xsl:if>
	    <tr>     				   
	    	<xsl:call-template name="details_table_auth_header">
	    		<xsl:with-param name="auth" select="$auth"/>
	    		<xsl:with-param name="number" select="$exec_total"/>
	    		<xsl:with-param name="message" select="$message"/>    		    		
	    		<xsl:with-param name="anchor" select="$anchor"/>
	   	  	</xsl:call-template>   	  	   	  	   	    	    	    	
	    </tr>             
    </xsl:if>

    <!-- total execution errors -->
    <xsl:if test="($exec_total) > 0">    
    	<xsl:variable name="errorsList" select="/ResultsSession/Exec/ExecViols/*[@auth=($auth)]"/>        
	    <tr>          
        <td align="left" colspan="3" >
   		<table class="doubleborder" bordercolor="{$exec_bdrcolor}" aligh="center" width="100%" rules="none" cellpadding='0' cellspacing='0'>
   		<xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
        </xsl:if>    	      
	    <xsl:call-template name="exec_error_details">
	       <xsl:with-param name="errorsList" select="($errorsList)"/>
	       <xsl:with-param name="urgent" select="($urgent)"/>
	       <xsl:with-param name="simpleMode" select="'false'"/>
	       <xsl:with-param name="authorInfo" select="'false'"/>
	    </xsl:call-template>
	    </table>
    	</td>
   		</tr>
    </xsl:if>
    
    <xsl:if test="($mode = 'single') or ($mode = 'summary' and ($exec_total > 0))">
    <tr>
    <td><br/></td>
    </tr>
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print execution details for each auth ============================ -->
    
    <xsl:template name="exec_details">
        <xsl:for-each select="/ResultsSession/Authors/Author">
        
            <xsl:call-template name="exec_author_details">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
                <xsl:with-param name="mode">summary</xsl:with-param>
            </xsl:call-template>
            
       </xsl:for-each> 
    </xsl:template>
    
    <!-- =================  te_author_subcategory_summary  ============================ -->
    
    <xsl:template name="te_author_subcategory_summary">
    <xsl:param name="subCategory"/>
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>
    
    <xsl:variable name="subCategoryCount" saxon:assignable="yes">0</xsl:variable>
    <xsl:variable name="subCategoryId" select="$subCategory/@id"/>
    <xsl:variable name="subCategoryName" select="$subCategory/@name"/>
    <xsl:variable name="subCategoryStats" select="/ResultsSession/Exec/Summary/Total/CategoryErrors/SubCategoryErrors[@subCat=$subCategoryId]"/>
    
    <xsl:if test="not(($urgent) = 'true')">
       <saxon:assign name="subCategoryCount" select="results:getTotalValue($subCategoryStats/@authCount,$authidx)"/>
    </xsl:if>    
    <xsl:if test="($urgent) = 'true'">
       <saxon:assign name="subCategoryCount" select="results:getTotalValue($subCategoryStats/@authUrgCount,$authidx)"/>
    </xsl:if>
    
    <xsl:if test="($subCategoryCount) > 0">
       <xsl:call-template name="te_error">
          <xsl:with-param name="name" select="$subCategoryName"/>
          <xsl:with-param name="total" select="($subCategoryCount)"/>
          <xsl:with-param name="level">2</xsl:with-param>
       </xsl:call-template>
       
       <xsl:for-each select="$subCategoryStats/TypeErrors">
    
          <xsl:variable name="typeErrorCount" saxon:assignable="yes">0</xsl:variable>
          <xsl:if test="not(($urgent) = 'true')">
             <saxon:assign name="typeErrorCount" select="results:getTotalValue(./@authCount,$authidx)"/>
          </xsl:if>    
          <xsl:if test="($urgent) = 'true'">
             <saxon:assign name="typeErrorCount" select="results:getTotalValue(./@authUrgCount,$authidx)"/>
          </xsl:if>
    
          <xsl:call-template name="te_error">
             <xsl:with-param name="name" select="@name"/>
             <xsl:with-param name="total" select="$typeErrorCount"/>
             <xsl:with-param name="level">3</xsl:with-param>
          </xsl:call-template>
          
       </xsl:for-each>
    </xsl:if>
    </xsl:template>

    <!-- =================  te_author_error_summary  ============================ -->
    
    <xsl:template name="te_author_error_summary">
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>

    <xsl:for-each select="/ResultsSession/Exec/Categories/Category">
    
       <xsl:variable name="categoryId" select="@id"/>
       <xsl:variable name="categoryStats" select="/ResultsSession/Exec/Summary/Total/CategoryErrors[@cat=$categoryId]"/>
       
       <xsl:variable name="categoryCount" saxon:assignable="yes">0</xsl:variable>
       <xsl:if test="not(($urgent) = 'true')">
          <saxon:assign name="categoryCount" select="results:getTotalValue($categoryStats/@authCount,$authidx)"/>
       </xsl:if>    
       <xsl:if test="($urgent) = 'true'">
          <saxon:assign name="categoryCount" select="results:getTotalValue($categoryStats/@authUrgCount,$authidx)"/>
       </xsl:if>
       
       <xsl:if test="($categoryCount) > 0">
       
          <xsl:call-template name="te_error">
             <xsl:with-param name="name"><xsl:value-of select="@name"/></xsl:with-param>
             <xsl:with-param name="total" select="$categoryCount"/>
             <xsl:with-param name="level">1</xsl:with-param>
          </xsl:call-template>
          
          <xsl:for-each select="./SubCategory">
             <xsl:call-template name="te_author_subcategory_summary">
                <xsl:with-param name="subCategory" select="."/>
                <xsl:with-param name="auth" select="$auth"/>
                <xsl:with-param name="authidx" select="$authidx"/>
                <xsl:with-param name="urgent" select="$urgent"/>
             </xsl:call-template>
          </xsl:for-each>
          
       </xsl:if>
    </xsl:for-each>

    </xsl:template>
    
    <!-- =================te_author_errors_summary ============================ -->
    
    <xsl:template name="te_author_errors_summary">
    <xsl:param name="auth"/>
    <xsl:param name="authidx"/>
    <xsl:param name="urgent"/>
    
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="te_summary_title">
    <xsl:with-param name="urgent" select="($urgent)"/>
    </xsl:call-template>    
    <tr>
    <td align="left">
    <table width='100%' class="doubleborder" bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0' rules="none">
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="te_author_error_summary">
       <xsl:with-param name="auth" select="($auth)"/>
       <xsl:with-param name="authidx" select="($authidx)"/>
       <xsl:with-param name="urgent" select="($urgent)"/>
    </xsl:call-template>
    </table>
    </td>
    </tr>    
    </table>
    </xsl:template>
            
    <!-- =================  print execution header ============================ -->
    
    <xsl:template name="exec_header">
    <xsl:param name="ref"/>
    <xsl:if test="not(string-length($ref) > 0)">
    <a name="te"></a>
    </xsl:if>
    <xsl:if test="string-length($ref) > 0">
    <a name="{$ref}"></a>
    </xsl:if>   
    <table class="header" width='{$width}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
        </xsl:if>
    <tr>
    <td width="15%"></td>
    <td align="center">    
        <div class="header"><xsl:value-of select="$RES_PARAMETER_TEST_EXECUTION"/></div>
    </td>
    <td width="15%" align="right" valign="bottom">
	  	<xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
           <xsl:call-template name="back_to_top"/>
        </xsl:if>
   		<saxon:assign name="first_back_to_top">false</saxon:assign>
    </td>
    </tr>
    </table>
    </xsl:template>

    <!-- =================  print execution coverage header ============================ -->
    
    <xsl:template name="te_coverage_header">
       <xsl:variable name="expand_cov_details" select="'javascript:expandCoverage()'"/>   
       <xsl:variable name="collapse_cov_details" select="'javascript:collapseCoverage()'"/>   
    <a name="tec"></a>
    <table width='{$width}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">        	
        	<xsl:attribute name="cols">30% 40% 30%</xsl:attribute>  			           
        </xsl:if>
    <tr>
    <td width="30%"/>
    
    <td width="40%" align="center">    
        <div class="small_header"><xsl:value-of select="$RES_PARAMETER_COVERAGE_SUMMARY"/></div>    
    </td>
    
	<td width="30%" align="right" nowrap="true">
	  	<xsl:if test="not($report_type = $email_report) and not($report_format_mode='pdf')">
	  	   <xsl:if test="($exec_cvg_details = 'true')">
				<xsl:variable name="href" saxon:assignable="yes" select="concat('javascript:openWin(',$qt,$cvg_html,$qt,')')"/>
	            <xsl:variable name="label" saxon:assignable="yes" select="concat($exec_cvg_details_type,' ',$RES_PARAMETER_DETAILED_COVERAGE_REPORT)"/>
		        <xsl:call-template name="standard_link_ref">
		           <xsl:with-param name="href" select="($href)"/>
		           <xsl:with-param name="label" select="($label)"/>
		           <xsl:with-param name="class">gray_red_link</xsl:with-param>
		        </xsl:call-template>
		        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	  	   </xsl:if>
	  	   <xsl:call-template name="standard_link_ref">
              <xsl:with-param name="href" select="$expand_cov_details"/>
              <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
              <xsl:with-param name="class">gray_link</xsl:with-param>
              <xsl:with-param name="id" select="expand_cov_details"/>
              <xsl:with-param name="email_class">red2</xsl:with-param>
           </xsl:call-template>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:call-template name="standard_link_ref">
              <xsl:with-param name="href" select="$collapse_cov_details"/>
              <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
              <xsl:with-param name="class">gray_link</xsl:with-param>
              <xsl:with-param name="id" select="collapse_cov_details"/>
              <xsl:with-param name="email_class">red2</xsl:with-param>
           </xsl:call-template>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
           <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    	   <xsl:call-template name="back_to_top"/>
	  	</xsl:if>
  	</td>
    </tr>
    </table>
    </xsl:template>    
       
    <!-- =================  print test execution coverage summary  ============================ -->
    
    <xsl:template name="te_coverage_summary">
    <table class="doubleborder" width='100%' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
       <td align='left'>
    
        <xsl:if test="($report_format_mode='pdf')">                         
            <BREAK-TABLE />                             
        </xsl:if>
       </td>
    </tr>
    <tr>
       <td>
         <xsl:variable name="breakMode" select="boolean(count(/ResultsSession/Exec/Coverage/CvgStats//CvgInfo) &gt; $breakingThreshold)"/>         
          <xsl:if test="($exec_cvg) > 0">
             <table width="100%" cellspacing="0" cellpadding="0" border="0">
                 <saxon:assign name="globalIndex" select="0"/>
                 <thread>
                     <td>
                     </td>
                        <xsl:for-each select="/ResultsSession/Exec/Coverage/Types/CvgType">
                            <td style="text-align:right">
                                <b><xsl:value-of select="@dispId"/></b>
                            </td>
                        </xsl:for-each>
                    </thread>
                <xsl:for-each select="/ResultsSession/Exec/Coverage/CvgStats/CvgInfo">
                    <xsl:call-template name="coverage_items">
                        <xsl:with-param name="depth" select="0"/>
                        <xsl:with-param name="singleType" select="count(/ResultsSession/Exec/Coverage/Types/CvgType) = 1"/>
                        <xsl:with-param name="breakMode" select="$breakMode"/>
                        <xsl:with-param name="canBreakHere" select="false"/>
                    </xsl:call-template>
                </xsl:for-each>
             </table>
          </xsl:if>
          <xsl:if test="not(($exec_cvg) > 0)">
             <xsl:value-of select="$RES_PARAMETER_NOT_AVAILABLE"/>
          </xsl:if>
       </td>
    </tr>
    </table>
    </xsl:template>

    <!-- =================  print exec coverage items ============================ -->
    
    <xsl:template name="coverage_items">
        <xsl:param name="depth"/>
        <xsl:param name="singleType"/> 
        <xsl:param name="breakMode"/>        
        <xsl:param name="canBreakHere"/>
        <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>    
        <xsl:call-template name="coverage_item">
            <xsl:with-param name="name" select="@elem"/>
            <xsl:with-param name="values" select="@val"/>
            <xsl:with-param name="numbers" select="@num"/>
            <xsl:with-param name="totals" select="@total"/>
            <xsl:with-param name="children" select="count(./CvgInfo)"/>
            <xsl:with-param name="singleType" select="$singleType"/>
            <xsl:with-param name="depth" select="$depth"/>
        </xsl:call-template>
        <xsl:variable name="displayChildren" select="boolean(string-length(@exp) > 0)"/>
        <xsl:variable name="numberChildren" select="count(./CvgInfo)"/>                        
        <xsl:variable name="childCounter" select="0" saxon:assignable="yes"/>
        <xsl:if test="count(./CvgInfo) and (($displayChildren = 'true') or not($report_type = $email_report))">          
        <tr>
            <td colspan="{$exec_cvg_types + 1}">
            <tbody id="cov_table_{$globalIndex}" width="100%" cellpadding="0" cellspacing="0" border="0">
                <xsl:if test="not($displayChildren = 'true')">
                    <xsl:attribute name="style">display:none</xsl:attribute>
                    <xsl:attribute name='class'>leaf</xsl:attribute>
                </xsl:if>
                <xsl:for-each select="./CvgInfo">
                        <saxon:assign name="childCounter" select="$childCounter + 1"/>
                        <xsl:call-template name="coverage_items">
                            <xsl:with-param name="depth" select="$depth + 1"/>
                            <xsl:with-param name="singleType" select="$singleType"/>
                            <xsl:with-param name="breakMode" select="$breakMode"/>
                            <xsl:with-param name="canBreakHere" select="not(boolean($childCounter = $numberChildren))"/>
                        </xsl:call-template>
                </xsl:for-each>
            </tbody>
            <xsl:if test="$canBreakHere">    
            <xsl:if test="count(./CvgInfo) &gt; 0">
            <xsl:if test="($report_format_mode='pdf')">
            <xsl:if test="$breakMode">
                <xsl:if test="$globalIndex &gt; $breakingSize">
                    <BREAK-TABLE />
                    <saxon:assign name="globalIndex" select="0" />
                </xsl:if>
            </xsl:if>
            </xsl:if>
            </xsl:if>
            </xsl:if>
            </td>
        </tr>
        </xsl:if>            
    </xsl:template>

 
    <!-- =================  print exec coverage item ============================ -->
    
    <xsl:template name="coverage_item">
        <xsl:param name="name"/>
        <xsl:param name="values"/>
        <xsl:param name="numbers"/>
        <xsl:param name="totals"/>
        <xsl:param name="children"/>
        <xsl:param name="singleType"/>
        <xsl:param name="depth"/>
        <xsl:variable name="vals" saxon:assignable="yes" select="$values"/>
        <xsl:variable name="tots" saxon:assignable="yes" select="$totals"/>
        <xsl:variable name="nums" saxon:assignable="yes" select="$numbers"/>
        
        <tr>
            <td style="padding-left:{$depth * 15}">
                <a class="exec_toggle_table" href="javascript:toggleExecTableVisibility('cov_table_{$globalIndex}');">
            <xsl:if test="not($report_type = $email_report) and ($children) > 0">
                <font color="{$expand_color}">+</font>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </xsl:if>
            <b><xsl:value-of select="($name)"/></b>
                </a>
            </td>
            <xsl:variable name="notCoverable" select="boolean($singleType) and not(@total &gt; 0)"/>
            <xsl:for-each select="/ResultsSession/Exec/Coverage/Types/CvgType">
                <td style="text-align:right" width="10%">
                <xsl:choose>
                    <xsl:when test="boolean($notCoverable)">
                        <xsl:value-of select="(@dispNoCvg)"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:variable name="value" saxon:assignable="yes" select="substring-before(($vals),';')"/>
                        <xsl:if test="not(string-length($value) > 0)">
                            <saxon:assign name="value" select="$vals"/>
                        </xsl:if>
                        <saxon:assign name="vals" select="substring-after(($vals),';')"/>
                        <xsl:variable name="total" saxon:assignable="yes" select="substring-before(($tots),';')"/>
                        <xsl:if test="not(string-length($total) > 0)">
                            <saxon:assign name="total" select="$tots"/>
                        </xsl:if>
                        <saxon:assign name="tots" select="substring-after(($tots),';')"/>
                        <xsl:variable name="number" saxon:assignable="yes" select="substring-before(($nums),';')"/>
                        <xsl:if test="not(string-length($number) > 0)">
                            <saxon:assign name="number" select="$nums"/>
                        </xsl:if>
                        <saxon:assign name="nums" select="substring-after(($nums),';')"/>
                        <xsl:choose>
                            <xsl:when test="($value) &lt; 40">
                                <font class="red"><b><xsl:value-of select="($value)"/></b></font>
                            </xsl:when>
                            <xsl:otherwise>
                                <b><xsl:value-of select="($value)"/></b>
                            </xsl:otherwise>
                        </xsl:choose>
                        <xsl:if test="($total &gt; 0)">
                            % [<xsl:value-of select="($number)"/>/<xsl:value-of select="($total)"/>]
                        </xsl:if>
                    </xsl:otherwise>
                </xsl:choose>
                </td>
            </xsl:for-each>
        </tr>
    </xsl:template>
    
    <!-- =================  print ju coverage summary and authors errors  ============================ -->
    
    <xsl:template name="exec_coverage_summary">
        <xsl:if test="($exec_cvg) > 0">
            <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>
                <tr>
                    <td>
                        <xsl:call-template name="te_coverage_summary"/>
                    </td>
                </tr>
                <xsl:if test="count(/ResultsSession/Exec/Coverage/Types/CvgType) &gt; 1">
                    <tr>
                        <td width="80%">
                            <table width='100%' border='0' bordercolor='{$cs_bdrcolor}' cellpadding='0' cellspacing='0'>
                                <xsl:if test="($report_format_mode='pdf')">
                                    <xsl:attribute name="cols">100%</xsl:attribute>
                                </xsl:if>
                                <tr>
                                    <td>
                                        <br/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/><b><xsl:value-of select="$RES_PARAMETER_LEGEND"/></b>
                                        <br/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    </td>
                                </tr>
                                <xsl:variable name="start_row" saxon:assignable="yes">true</xsl:variable>
                                
                                <xsl:if test="not($report_format_mode='pdf')">
                                    <xsl:for-each select="/ResultsSession/Exec/Coverage/Types/CvgType">
                                        <xsl:if test="boolean($start_row)">
                                            <tr/>
                                        </xsl:if>
                                        <td>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                            <b><xsl:value-of select="@dispId"/></b> - <xsl:value-of select="@dispName"/><br/>
                                        </td>
                                        <saxon:assign name="start_row" select="not($start_row)"/>
                                    </xsl:for-each>
                                </xsl:if>
                                <xsl:if test="($report_format_mode='pdf')">
                                    <xsl:for-each select="/ResultsSession/Exec/Coverage/Types/CvgType">
                                        <tr>
                                            <td>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                                <b><xsl:value-of select="@dispId"/></b> - <xsl:value-of select="@dispName"/><br/>
                                            </td>
                                        </tr>
                                        <saxon:assign name="start_row" select="not($start_row)"/>
                                    </xsl:for-each>
                                </xsl:if>
                            </table>
                        </td>
                    </tr>
                </xsl:if>
            </table>
        </xsl:if>
    </xsl:template>    
        
        
    <!-- =================  print executed tests details  ============================ -->
    
    <xsl:template name="executed_tests_details">
        <xsl:if test="($exec_details) > 0">
            <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>               
                <tr>
                    <td>
                        <xsl:call-template name="executed_tests_files_summary"/>
                    </td>
                </tr>
            </table>
        </xsl:if>
    </xsl:template>    
    
    <!-- =================  print executed tests summary ============================ -->
    
    <xsl:template name="executed_tests_files_summary">
    
       <xsl:variable name="expand_exec_details" select="'javascript:expandExecDetails()'"/>   
       <xsl:variable name="collapse_exec_details" select="'javascript:collapseExecDetails()'"/>   
    
       <table width='100%' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
          <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
          </xsl:if>               
       <tr><td>
         <table width="100%" border="0" cellpadding="0" cellspacing="0">
             <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">100%</xsl:attribute>
             </xsl:if>               
          <tr>
          <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
            <td width="40%"></td>
          </xsl:if>
          <td width="20%" align='center'>
            <div class="small_header"><xsl:value-of select="$RES_PARAMETER_EXECUTED_TESTS_DETAILS"/></div>
          </td>
          <xsl:if test="not(($report_type) = ($email_report)) and not($report_format_mode='pdf')">          
          <td align="right" width="40%">
             <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="$expand_exec_details"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_EXPAND_ALL"/></xsl:with-param>
                <xsl:with-param name="class">gray_red_link</xsl:with-param>
                <xsl:with-param name="id" select="expand_exec_details"/>
                <xsl:with-param name="email_class">red2</xsl:with-param>
             </xsl:call-template>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:call-template name="standard_link_ref">
                <xsl:with-param name="href" select="$collapse_exec_details"/>
                <xsl:with-param name="label"><xsl:value-of select="$RES_PARAMETER_COLLAPSE_ALL"/></xsl:with-param>
                <xsl:with-param name="class">gray_red_link</xsl:with-param>
                <xsl:with-param name="id" select="collapse_exec_details"/>
                <xsl:with-param name="email_class">red2</xsl:with-param>
             </xsl:call-template>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
             <xsl:call-template name="back_to_top"/>
          </td>
          </xsl:if> 
          </tr>
        </table>
       </td></tr>
       <tr><td>
       <table class="doubleborder" bordercolor="{$cs_bdrcolor}" aligh="center" width="100%" rules="none">
       <xsl:if test="($report_format_mode='pdf')">
          <xsl:attribute name="cols">100%</xsl:attribute>
       </xsl:if>
       <tr><td align="left">
          <xsl:if test="($exec_details) > 0">
            <saxon:assign name="globalIndex" select="0"/>
          	<xsl:if test="($test_cases_details) = 'true'">
                <saxon:assign name="globalDummy" select="execdetails:clearData()"/>
            </xsl:if>
            <table border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0' width="100%">	  
            <xsl:for-each select="/ResultsSession/ExecutedTestsDetails/*">
                <xsl:call-template name="executed_tests_tree">
                    <xsl:with-param name="depth">0</xsl:with-param>
                    <xsl:with-param name="canBreakHere" select="false"/>
                </xsl:call-template>
            </xsl:for-each>
            </table>
          </xsl:if>
          <xsl:if test="not(($exec_details) > 0)">
            <xsl:value-of select="$RES_PARAMETER_NOT_AVAILABLE"/>
          </xsl:if>
       </td></tr>
       </table>
       </td></tr>
       </table>
    </xsl:template>

    <!-- =================  print execution details reports  ============================ -->
    
    <xsl:template name="execution_details_reports">
        <xsl:if test="execdetails:getBooleanFromExtension('hasNextDetailedReport','')">
            <br/>
            <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">20% 60% 20%</xsl:attribute>
                </xsl:if>               
	          <tr>
              <td width="20%"></td>
		      <td width="60%" align="center"><div class="small_header"><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_ADDITIONAL_REPORTS')"/></div></td>
		      <td width="20%" align="right">
		         <xsl:if test="not($report_type = $email_report)">
		           <xsl:call-template name="back_to_top"/>
		         </xsl:if>
		      </td>
	          </tr>
            </table>
            <xsl:call-template name="execution_details_reports_summary"/>
        </xsl:if>
    </xsl:template>
    
    <!-- =================  print execution details reports ============================ -->

    <xsl:template name="execution_details_reports_summary">
    
       <table class="singleborder" bordercolor="{$cs_bdrcolor}" aligh="center" width="100%" cellpadding='0' cellspacing='0'>
       <xsl:if test="($report_format_mode='pdf')">
          <xsl:attribute name="cols">30% 70%</xsl:attribute>
       </xsl:if>
        <xsl:variable name="VIEW_REPORT" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_VIEW_REPORT')"/>
        <xsl:variable name="NA" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_NA')"/>
        <xsl:variable name="PASSED" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_PASSED')"/>
        <xsl:variable name="FAILED" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_FAILED')"/>
       <tr bgcolor="{$exec_bcolor}">
           <td class="singleborder" align="center"><b><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_TEST_EXECUTION_CONTEXT')"/></b></td>
           <xsl:if test="execdetails:getBooleanFromExtension('hasAnyObjectCoverageReport','')">
           	<td class="singleborder" align="center"><b><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_ASSEMBLY_COVERAGE')"/></b></td>
           </xsl:if>
           <xsl:if test="execdetails:getBooleanFromExtension('hasAnyExecutionReport','')">
           	<td class="singleborder" align="center"><b><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_TEST_EXECUTION_DETAILS')"/></b></td>
           	<td class="singleborder" align="center"><b><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_OVERALL_STATUS')"/></b></td>
           </xsl:if>
       </tr>
       <saxon:while test="execdetails:getBooleanFromExtension('hasNextDetailedReport','')">
        	<saxon:assign name="globalDummy" select="execdetails:getBooleanFromExtension('moveToNextDetailedReport', '')"/>
        	
	   		<xsl:variable name="cov_href" select="concat('javascript:openWin(',$qt,execdetails:getStringFromExtension('getObjectCoverageReportUrl', ''),$qt,')')"/>
       		
   			<xsl:variable name="exec_href" select="concat('javascript:openWin(',$qt,execdetails:getStringFromExtension('getExecutionReportUrl', ''),$qt,')')"/>
   			<xsl:variable name="project_status" select="execdetails:getStringFromExtension('getExecutionReportStatus', '')"/>
       		
       		<xsl:variable name="project_name" select="execdetails:getStringFromExtension('getDetailedReportProject', '')"/>
	        <xsl:variable name="link_class" saxon:assignable="yes">blue_link</xsl:variable>
       <tr>
       		<td align="left" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        	<xsl:value-of select="($project_name)"/>
            </td>
            <xsl:if test="execdetails:getBooleanFromExtension('hasAnyObjectCoverageReport','')">
            	<xsl:if test="not($cov_href=concat('javascript:openWin(',$qt,$qt,')'))">
	           		<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	        		<xsl:call-template name="standard_link_ref">
	         			<xsl:with-param name="href" select="($cov_href)"/>
	         			<xsl:with-param name="label" select="($VIEW_REPORT)"/>
	     				<xsl:with-param name="class" select="($link_class)"/>
	  				</xsl:call-template>
	           		</td>
           		</xsl:if>
           		<xsl:if test="$cov_href=concat('javascript:openWin(',$qt,$qt,')')">
	           		<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	        		<xsl:value-of select="($NA)"/>
	           		</td>
           		</xsl:if>
            </xsl:if>
            <xsl:if test="execdetails:getBooleanFromExtension('hasAnyExecutionReport','')">
            	<xsl:if test="not($exec_href=concat('javascript:openWin(',$qt,$qt,')'))">
	            	<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	        		<xsl:call-template name="standard_link_ref">
	         			<xsl:with-param name="href" select="($exec_href)"/>
	     				<xsl:with-param name="label" select="($VIEW_REPORT)"/>
	     				<xsl:with-param name="class" select="($link_class)"/>
	  				</xsl:call-template>
	           		</td>
	           		
	           		<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	            	<xsl:if test="($project_status='true')">
	            		<font color="green"><xsl:value-of select="($PASSED)"/></font>
	            	</xsl:if>
	            	<xsl:if test="($project_status='false')">
	            		<font color="red"><xsl:value-of select="($FAILED)"/></font>
	            	</xsl:if>
	            	</td>
            	</xsl:if>
            	<xsl:if test="$exec_href=concat('javascript:openWin(',$qt,$qt,')')">
	            	<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	        		<xsl:value-of select="($NA)"/>
	           		</td>
	           		<td align="center" class="singleborder"><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	            	<xsl:value-of select="($NA)"/>
	            	</td>
            	</xsl:if>
           	</xsl:if>
       </tr>
       </saxon:while>
       </table>
    </xsl:template>

    <!-- ================= display executed tests tree nodes ============================ -->

    <xsl:template name="executed_tests_tree">
        <xsl:param name="depth" />
        <xsl:param name="canBreakHere" />

        <xsl:variable name="errorsCount" saxon:assignable="yes">0</xsl:variable>
        <xsl:variable name="errorsList" saxon:assignable="yes" />
        <xsl:variable name="testId" select="@id" />

        <xsl:if test="boolean($dev_errors = 'true' and (name() = 'Test') and string-length($testId) > 0)">
            <saxon:assign name="errorsList" select="key('execViolKey',@id)" />
            <saxon:assign name="errorsCount" select="count($errorsList)" />
        </xsl:if>

        <xsl:variable name="isExpandable"
            select="boolean(not($report_type = $email_report) and ( (count(./*) > 0) or $errorsCount > 0) )" />
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:if test="$canBreakHere">
                <xsl:if test="$globalIndex &gt; $breakingSize">
                    <BREAK-TABLE />
                    <saxon:assign name="globalIndex" select="0" />
                </xsl:if>
            </xsl:if>
        </xsl:if>

        <xsl:if test="(name() = 'Project')">
            <saxon:assign name="globalDummy" select="execdetails:setProjectName(@name)"/>
        </xsl:if>
        
        <xsl:if test="not(name() = 'Test')">
            <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
            <tr>
                <xsl:if test="(name() = 'Total')">
                    <td style="padding-left:{$depth * 15}"><a class="exec_toggle_table" href="javascript:toggleExecTableVisibility('exec_table_{$globalIndex}');"><font color="{$expand_color}">+</font><xsl:value-of select="($nbsp)" disable-output-escaping="yes" /><b>Total</b></a></td>
                </xsl:if>
                <xsl:if test="not(name() = 'Total')">
                    <td style="padding-left:{$depth * 15}"><a class="exec_toggle_table" href="javascript:toggleExecTableVisibility('exec_table_{$globalIndex}');"><font color="{$expand_color}">+</font><xsl:value-of select="($nbsp)" disable-output-escaping="yes" /><b><xsl:value-of select="@name"/></b></a></td>
                </xsl:if>
                <td class="tc_statistic">[PASS=<xsl:value-of select="@pass"/> FLD=<xsl:value-of select="@fail"/> / TOT=<xsl:value-of select="(@pass + @fail)"/>]</td>
            </tr>

            <xsl:variable name="putHR" select="0" saxon:assignable="yes" />

            <tr><td colspan="2"><table border="0" width="100%" id="exec_table_{$globalIndex}" cellpadding="0" cellspacing="0">
            <xsl:if test="($depth > 1) and not($report_type = $email_report)">
                <xsl:attribute name="style">display:none</xsl:attribute>
            </xsl:if>
            <xsl:if test="name() = 'TestSuite'">
                <saxon:assign name="globalDummy" select="execdetails:setTestCase(@id, 0)"/>
                <saxon:while test="execdetails:hasMoreStaticDetails()">
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextStaticDetail()"/>
                    <xsl:call-template name="executed_test_detail">
                        <xsl:with-param name="depth" select="$depth + 1"/>
                        <xsl:with-param name="detail_type">static</xsl:with-param>
                    </xsl:call-template>
                </saxon:while>
            </xsl:if>
            <xsl:variable name="childCounter" select="0" saxon:assignable="yes" />
            <xsl:for-each select="./*">
                <xsl:sort select="@name" />
                <saxon:assign name="childCounter" select="$childCounter + 1" />
                <xsl:call-template name="executed_tests_tree">
                    <xsl:with-param name="depth" select="$depth + 1" />
                    <xsl:with-param name="canBreakHere" select="($errorsCount > 0) or ($childCounter > 1)" />
                </xsl:call-template>
                <xsl:if test="name() = 'Test'">
                   <saxon:assign name="putHR" select="1" />
                </xsl:if>
                <xsl:if test="not(name() = 'Test')">
                   <saxon:assign name="putHR" select="0" />
                </xsl:if>
            </xsl:for-each>
            <xsl:if test="$putHR">
                <tr><td colspan="2"><hr/></td></tr>
            </xsl:if>
            </table></td></tr>
        </xsl:if>
        <xsl:if test="(name() = 'Test') and ((@pass + @fail) > 1)">
            <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
            <xsl:variable name="tc_color" saxon:assignable="yes" select="$tc_passed"/>
            <xsl:if test="(@fail > 0)">
                <saxon:assign name="tc_color" select="$tc_failed"/>
            </xsl:if>
            <tr>
                <td style="padding-left:{$depth * 15}" bgcolor="{$tc_bcolor}"><b><a class="exec_toggle_table" href="javascript:toggleExecTableVisibility('exec_table_{$globalIndex}');"><font color="{$expand_color}">+</font><xsl:value-of select="($nbsp)" disable-output-escaping="yes" /><font color="{$tc_color}"><xsl:value-of select="@name"/></font></a></b></td>
                <td class="tc_statistic_ds" bgcolor="{$tc_bcolor}">[PASS=<xsl:value-of select="@pass"/> FLD=<xsl:value-of select="@fail"/> / TOT=<xsl:value-of select="(@pass + @fail)"/>]</td>
            </tr>
            <tr><td colspan="2"><table border="0" width="100%" id="exec_table_{$globalIndex}" cellpadding="0" cellspacing="0">
                <xsl:if test="($depth > 1) and not($report_type = $email_report)">
                    <xsl:attribute name="style">display:none</xsl:attribute>
                </xsl:if>
                <saxon:assign name="globalDummy" select="execdetails:setTestCase(@id, @pass + @fail)"/>
                <saxon:while test="execdetails:hasMoreStaticDetails()">
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextStaticDetail()"/>
                    <xsl:call-template name="executed_test_detail">
                        <xsl:with-param name="depth" select="$depth + 1"/>
                        <xsl:with-param name="detail_type">static</xsl:with-param>
                    </xsl:call-template>
                </saxon:while>
                <saxon:while test="execdetails:hasMoreDynamicDetails()">
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetail()"/>
                    <xsl:call-template name="executed_test_detail">
                        <xsl:with-param name="depth" select="$depth + 1"/>
                        <xsl:with-param name="detail_type">dynamic</xsl:with-param>
                    </xsl:call-template>
                </saxon:while>
                <saxon:while test="execdetails:hasMoreDataSourceTestCases()">
                    <saxon:assign name="globalDummy" select="execdetails:moveToNextDataSourceTestCase()"/>
                    <xsl:call-template name="executed_test_case">
                        <xsl:with-param name="depth" select="$depth + 1"/>
                        <xsl:with-param name="name">
                        <xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_DATA_SOURCE_ROW')"/>&#160;<xsl:value-of select="execdetails:getDataSourceIteration()"/></xsl:with-param>
                        <xsl:with-param name="fail" select="execdetails:isDataSourceTestCaseFailed()"/>
                    </xsl:call-template>
                </saxon:while>
            </table></td></tr>
        </xsl:if>
        <xsl:if test="((name() = 'Test') and not((@pass + @fail) > 1))">
            <saxon:assign name="globalDummy" select="execdetails:setTestCase(@id, 1)"/>
            <xsl:call-template name="executed_test_case">
                <xsl:with-param name="depth" select="$depth" />
                <xsl:with-param name="name" select="@name"/>
                <xsl:with-param name="fail" select="@fail > 0"/>
            </xsl:call-template>
        </xsl:if>
    </xsl:template>

    <xsl:template name="executed_test_case">
        <xsl:param name="depth"/>
        <xsl:param name="name"/>
        <xsl:param name="fail"/>
        
        <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
        <xsl:variable name="status_capital" saxon:assignable="yes" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_PASSED')"/>
        <xsl:variable name="status" saxon:assignable="yes" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_PASSED_LC')"/>
        <xsl:variable name="tc_color" saxon:assignable="yes" select="$tc_passed"/>
        <xsl:if test="$fail">
            <saxon:assign name="status_capital" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_FAILED')"/>
            <saxon:assign name="status" select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_FAILED_LC')"/>
            <saxon:assign name="tc_color" select="$tc_failed"/>
        </xsl:if>        
        <tr>
            <td style="padding-left:{$depth * 15}" bgcolor="{$tc_bcolor}"><b><a class="exec_toggle_table" href="javascript:toggleExecTableVisibility('exec_table_{$globalIndex}');"><font color="{$expand_color}">+</font><xsl:value-of select="($nbsp)" disable-output-escaping="yes" /><font color="{$tc_color}"><xsl:value-of select="$name"/></font></a></b></td>
            <td style="text-align:right" bgcolor="{$tc_bcolor}"><b><font color="{$tc_color}"><xsl:value-of select="($status_capital)"/></font></b></td>
        </tr>
        <tr>
            <td colspan="2">
                <table border="0" width="100%" id="exec_table_{$globalIndex}">
                    <xsl:if test="($depth > 1) and not($report_type = $email_report)">
                        <xsl:attribute name="style">display:none</xsl:attribute>
                    </xsl:if>
                    <saxon:while test="execdetails:hasMoreStaticDetails()">
                        <saxon:assign name="globalDummy" select="execdetails:moveToNextStaticDetail()"/>
                        <xsl:call-template name="executed_test_detail">
                            <xsl:with-param name="depth" select="$depth + 1"/>
                            <xsl:with-param name="detail_type">static</xsl:with-param>
                        </xsl:call-template>
                    </saxon:while>
                    <saxon:while test="execdetails:hasMoreDynamicDetails()">
                        <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetail()"/>
                        <xsl:call-template name="executed_test_detail">
                            <xsl:with-param name="depth" select="$depth + 1"/>
                            <xsl:with-param name="detail_type">dynamic</xsl:with-param>
                        </xsl:call-template>
                    </saxon:while>
                    <tr>
                        <td style="padding-left:{($depth + 1) * 15}">
                            <font color="{$tc_color}"><xsl:value-of select="execdetails:getStringFromExtension('externalizeString','RES_REPORT_STATUS')"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="$status"/></font>
                        </td>
                    </tr>
                </table>
            </td>
        </tr>
    </xsl:template>
    
    <xsl:template name="executed_test_detail">
        <xsl:param name="depth"/>
        <xsl:param name="detail_type"/>
        <xsl:if test="($detail_type) = 'dynamic'">
            <xsl:variable name="desc_color" saxon:assignable="yes">#000000</xsl:variable>
            <xsl:if test="(execdetails:getDynamicDetailSeverity() = 1)">
                <saxon:assign name="desc_color" select="$tc_failed"/>
            </xsl:if>
            <tr>
                <td style="padding-left:{$depth * 15}">
                    <font color="{$desc_color}">
                    <xsl:variable name="reportMessage" select="execdetails:getDynamicDetailTxt()" />
                    <xsl:if test="string-length($reportMessage) > 0">
                        <xsl:call-template name="text_line_breaks_links">
                            <xsl:with-param name="text" select="$reportMessage"/>
                        </xsl:call-template>
                    </xsl:if>
                    </font>
                </td>
            </tr>
            <saxon:while test="execdetails:hasMoreDynamicDetailStackTraceElements()">
                <saxon:assign name="globalDummy" select="execdetails:moveToNextDynamicDetailStackTraceElement()"/>
                <tr>
                    <td style="padding-left:{$depth * 15 + 10}">
                        <font color="{$desc_color}"><xsl:value-of select="concat('at ',execdetails:getDynamicDetailStackTraceElement())"/></font>
                    </td>
                </tr>
                <saxon:assign name="globalIndex" select="$globalIndex+ 1"/>
            </saxon:while>
        </xsl:if>
        <xsl:if test="($detail_type) = 'static'">
            <xsl:variable name="testDetail" select="execdetails:getStaticDetail()" />
            <tr>
                <td style="padding-left:{$depth * 15}">
                    <xsl:call-template name="text_line_breaks_links">
                        <xsl:with-param name="text" select="$testDetail"/>
                    </xsl:call-template>
                </td>
            </tr>
        </xsl:if>
    </xsl:template>

    <!-- ================= print text with preserving line breaks and html links ============================ -->
    <xsl:template name="text_line_breaks_links">
        <xsl:param name="text"/>
        <xsl:variable name="list" select="textutil:splitText($text)"/>
        <xsl:variable name="size" select="textutil:getListSize($list)"/>
        <xsl:variable name="index" saxon:assignable="yes">0</xsl:variable>
        <saxon:while test="$size > $index">
            <xsl:choose>
                <xsl:when test="textutil:isTextInfoURL($list, $index)">
                    <a>
                        <xsl:attribute name="href">
                            <xsl:value-of select="textutil:getTextInfoText($list, $index)" />
                        </xsl:attribute>
                        <b><xsl:value-of select="textutil:getTextInfoText($list, $index)" /></b>
                    </a>
                </xsl:when>
                <xsl:otherwise>
                    <xsl:value-of select="textutil:getTextInfoText($list, $index)" />
                </xsl:otherwise>
            </xsl:choose>
            <xsl:choose>
                <xsl:when test="textutil:isTextInfoLineBreak($list, $index)">
                    <br/>
                </xsl:when>
                <xsl:otherwise>
                    <xsl:text> </xsl:text>
                </xsl:otherwise>
            </xsl:choose>
            <saxon:assign name="index" select="$index + 1"/>
        </saxon:while>
    </xsl:template>
    
    <!-- =================  print executed tests violations  ============================ -->
    
    <xsl:template name="executed_tests_violations">
        <xsl:param name="errorsList"/>
        
        <table width="75%" class="details">
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">75% 25%</xsl:attribute>
            </xsl:if>            
            <xsl:call-template name="exec_error_details">
               <xsl:with-param name="errorsList" select="($errorsList)"/>
               <xsl:with-param name="urgent" select="'false'"/>
           <xsl:with-param name="simpleMode" select="'true'"/>
               <xsl:with-param name="authorInfo" select="'true'"/>
            </xsl:call-template>
        </table>
    </xsl:template>     
	
	
	
	
	
	
	
	
    <!--xsl:include href="res_functional.xsl" /-->
	<!-- ================ print functional menu ======================= -->
    <xsl:template name="display_functional_menu">
        <xsl:param name="isFunctional"/>
       	<xsl:param name="auth"/>
           
	    <xsl:variable name="href" saxon:assignable="yes"/>
	    <xsl:if test="not($auth)">
	    	<xsl:choose>
                 <xsl:when test="($isFunctional) = 'true'">
                     <saxon:assign name="href">#func</saxon:assign>
                 </xsl:when>
                 <xsl:otherwise>
                     <saxon:assign name="href">#change</saxon:assign>
                 </xsl:otherwise>
             </xsl:choose>
	    </xsl:if>
	    <xsl:if test="$auth">
	    	<xsl:choose>
                 <xsl:when test="($isFunctional) = 'true'">
                 	 <saxon:assign name="href" select="concat('#func_',$auth)"/>
                 </xsl:when>
                 <xsl:otherwise>
                     <saxon:assign name="href" select="concat('#change_',$auth)"/>
                 </xsl:otherwise>
             </xsl:choose>
	    </xsl:if>
        
        
        <xsl:if test="(($functional > 0) and ($isFunctional = 'true')) or (($change_advisor > 0) and ($isFunctional = 'false'))">                                                                                            
                    <xsl:variable name="caption" saxon:assignable="yes"/>
                    <xsl:choose>
                        <xsl:when test="($isFunctional) = 'false'">
                        	<saxon:assign name="caption" select="$RES_PARAMETER_CHANGE_IMPACT" />
                        </xsl:when>
                        <xsl:when test="($toolName='Virtualize')">
                        	<saxon:assign name="caption" select="$RES_PARAMETER_PROVISIONING_ACTIONS"/>
                        </xsl:when>
                        <xsl:otherwise>
                        	<saxon:assign name="caption" select="$RES_PARAMETER_FUNCTIONAL_TESTS"/>
                        </xsl:otherwise>
                    </xsl:choose>
			        <xsl:call-template name="display_linked_menu_item">
				  	 <xsl:with-param name="text" select="$caption" />
				     <xsl:with-param name="link" select="$href" />
				    </xsl:call-template>	    	                      
                
        </xsl:if>
    </xsl:template>
    
    <!-- =================  print functional header ============================ -->
    <xsl:template name="func_header">
        <xsl:param name="ref" />
        <xsl:param name="isFunctional" />
        <xsl:if test="not(string-length($ref) > 0)">
            <xsl:variable name="anchor_ref" saxon:assignable="yes"/>
            <xsl:choose>
                <xsl:when test="($isFunctional) = 'true'">
                    <saxon:assign name="anchor_ref">func</saxon:assign>
                </xsl:when>
                <xsl:otherwise>
                    <saxon:assign name="anchor_ref">change</saxon:assign>
                </xsl:otherwise>
            </xsl:choose>
            <a name="{$anchor_ref}" />
        </xsl:if>
        <xsl:if test="string-length($ref) > 0">
            <a name="{$ref}" />
        </xsl:if>
        <table width="{$width}"  border="0"
            bordercolor="{$func_bdrcolor}" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
               <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
            </xsl:if>
            <tr>
                <td width="15%"></td>
                <td align="center">                    
                   <div class="header">
                       <xsl:choose>
                           <xsl:when test="($isFunctional) = 'false'">
                               <xsl:value-of select="$RES_PARAMETER_CHANGE_IMPACT"/>
                           </xsl:when>
                           <xsl:when test="($toolName='Virtualize')">
                               <xsl:value-of select="$RES_PARAMETER_PROVISIONING_ACTIONS"/>
                           </xsl:when>
                           <xsl:otherwise>
                               <xsl:value-of select="$RES_PARAMETER_FUNCTIONAL_TESTS" />
                           </xsl:otherwise>
                       </xsl:choose>
                   </div>
                </td>
                <td width="15%" align="right" valign="bottom">
	  	           <xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
                      <xsl:call-template name="back_to_top"/>
                   </xsl:if>
   		           <saxon:assign name="first_back_to_top">false</saxon:assign>
                </td>
            </tr>
        </table>
    </xsl:template>
    
    <!-- =================  func_authors_summary ============================ -->
    <xsl:template name="func_authors_summary">
        <xsl:param name="isFunctional"/>
    	<xsl:call-template name="authors_header"/>
        <table align="center" class="singleborder" width="{$authors_width}" bordercolor='{$func_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">50% 25% 25%</xsl:attribute>
            </xsl:if>
            <tr bgcolor="{$func_bcolor}">
                <td class="singleborder" width="50%" align="center">
                    <b><xsl:value-of select="$RES_PARAMETER_AUTHOR" /></b>
                </td>
                <td class="singleborder" width="25%" align="center">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_TASKS" />
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_CHANGES" />
                        </xsl:otherwise>
                    </xsl:choose></b>
                    <!--  NYI These options are not yet supported
                        <xsl:value-of select="$RES_PARAMETER_SUPPRESSED"/>
                        <xsl:value-of select="$RES_PARAMETER_TOTAL_RECOMMENDED"/> -->
                </td>
                <td class="singleborder" width="25%" align="center">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_FAILED_TESTS"/>
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_CHANGED_TESTS"/>
                        </xsl:otherwise>
                    </xsl:choose></b>
                        
                </td>
            </tr>
            <xsl:call-template name="func_author_list">
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </table>
    </xsl:template>
    
    <!-- ===================== get complete name for test ========= -->
    <xsl:template name="func_test_name">
        <xsl:param name="includePath"/>
        <xsl:param name="name"/>
        <xsl:param name="testID"/>
        <xsl:param name="testNode"/>
        <xsl:choose>
            <xsl:when test="($includePath)">
                <xsl:call-template name="parent_path_to_test">
                    <xsl:with-param name="dirty_path" select="($testID)" />
                </xsl:call-template>
                <xsl:variable name="pathToTest">
                    <xsl:call-template name="path_to_test">
                        <xsl:with-param name="current_node" select="($testNode)"/>
                    </xsl:call-template>
                </xsl:variable>
                <xsl:if test="not(($pathToTest) = '')">
                    - <xsl:value-of select="($pathToTest)"/>
                </xsl:if>
            </xsl:when>
            <xsl:otherwise>
                <xsl:value-of select="($name)"/>
            </xsl:otherwise>
        </xsl:choose>
    </xsl:template>
    
    <!-- ===================== get parent path for test =========== -->
    <xsl:template name="parent_path_to_test">
        <xsl:param name="dirty_path"/>
        <xsl:variable name="trim_start" select="substring-after(($dirty_path),':///')"/>
        
        <xsl:variable name="clean_path" select="substring-before(($trim_start),'#')" saxon:assignable="yes"/>

        <xsl:if test="not(string-length($clean_path) > 0)">
            <saxon:assign name="clean_path" select="substring-before(($trim_start),'.')"/>
        </xsl:if>
        <xsl:value-of select="($clean_path)"/>
    </xsl:template>

    <!-- =================  get path to test ================== -->
    <xsl:template name="path_to_test">
        <xsl:param name="current_node"/>
        <xsl:variable name="path" saxon:assignable="yes"/>
        
        <xsl:for-each select="($current_node)">
            <xsl:if test="(name() = 'TestSuite' or name() = 'Test') and contains(@id, '#')">
                <xsl:variable name="parent_path">
                    <xsl:call-template name="path_to_test">
                        <xsl:with-param name="current_node" select=".."/>
                    </xsl:call-template>
                </xsl:variable>
                <xsl:choose>
                    <xsl:when test="($parent_path) = ''">
                        <saxon:assign name="path" select="@name"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="path" select="concat(($parent_path),'/',@name)"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:if>
        </xsl:for-each>
        <xsl:value-of select="($path)"/>
    </xsl:template>
    
    <!-- =================  get total failed tests for a test suite for an author ====== -->
    <xsl:template name="total_failed_sub_tests">
        <xsl:param name="suite"/>
        <xsl:param name="auth"/>
        <xsl:param name="isFunctional"/>
        
        <xsl:variable name="success">
            <xsl:call-template name="total_success_sub_tests">
                <xsl:with-param name="suite" select="($suite)"/>
                <xsl:with-param name="auth" select="($auth)"/>
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </xsl:variable>
        <xsl:variable name="total">
            <xsl:call-template name="total_sub_tests">
                <xsl:with-param name="suite" select="($suite)"/>
                <xsl:with-param name="isFunctional" select="$isFunctional"/>
            </xsl:call-template>
        </xsl:variable>
        <xsl:variable name="failed" select="($total) - ($success)"/>
        <xsl:value-of select="($failed)"/>
    </xsl:template>
    
    <!-- =================  get total tests for a test suite  =============== -->
    <xsl:template name="total_sub_tests">
        <xsl:param name="suite"/>
        <xsl:param name="isFunctional"/>
        
        <xsl:variable name="test_count" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($isFunctional) = 'true'">
                <saxon:assign name="test_count" select="$suite/@total"/>
            </xsl:when>
            <xsl:otherwise>
                <saxon:assign name="test_count" select="$suite/@changeTotal"/>
            </xsl:otherwise>
        </xsl:choose>
        <xsl:value-of select="($test_count)"/>
    </xsl:template>

    <!-- =================  get total succeeded tests for a test suite for an author ======= -->
    <xsl:template name="total_success_sub_tests">
        <xsl:param name="suite"/>
        <xsl:param name="auth"/>
        <xsl:param name="isFunctional"/>
    
        <xsl:variable name="test_count" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($auth) = ''">
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                        <saxon:assign name="test_count" select="$suite/@pass"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="test_count" select="$suite/@changePass"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:when>
            <xsl:otherwise>
            <!-- not implemented -->
               <saxon:assign name="test_count" select="-20"/>
            </xsl:otherwise>
        </xsl:choose>
        
        <xsl:value-of select="($test_count)"/>
    </xsl:template>
    
    <!-- =================  get total tests ================== -->
    <xsl:template name="total_tests">
        <xsl:param name="isFunctional"/>
        <xsl:variable name="test_count" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($isFunctional) = 'true'">
                <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@total"/>
            </xsl:when>
            <xsl:otherwise>
                <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@changeTotal"/>
            </xsl:otherwise>
        </xsl:choose>
        
        <xsl:value-of select="($test_count)"/>
    </xsl:template>
    
    <!-- =================  get total failed tests for an author =========== -->
    <xsl:template name="total_failed_tests">
        <xsl:param name="auth"/>
        <xsl:param name="isFunctional"/>
    
        <xsl:variable name="test_count" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($auth) = ''">
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                        <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@fail"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@change"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:when>
            <xsl:otherwise>
            <!-- not implemented -->
               <saxon:assign name="test_count" select="-20"/>
            </xsl:otherwise>
        </xsl:choose>

        <xsl:value-of select="($test_count)"/>
    </xsl:template>
    
    <!-- =================  get total successful tests for an author ======= -->
    <xsl:template name="total_successful_tests">
        <xsl:param name="auth"/>
        <xsl:param name="isFunctional"/>
        
        <xsl:variable name="test_count" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($auth) = ''">
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                        <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@pass"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="test_count" select="/ResultsSession/ExecutedTestsDetails/Total/@changePass"/>
                    </xsl:otherwise>
                </xsl:choose>
            </xsl:when>
            <xsl:otherwise>
            <!-- not implemented -->
               <saxon:assign name="test_count" select="-20"/>
            </xsl:otherwise>
        </xsl:choose>
        <xsl:value-of select="($test_count)"/>
    </xsl:template>
    
    <!-- =================  print functional test summary info ============= -->
    <xsl:template name="func_tests_summary">
        <xsl:param name="auth"/>
        <xsl:param name="isFunctional"/>
        
        <xsl:variable name="totalTests">
            <xsl:call-template name="total_tests">
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </xsl:variable>
        <xsl:variable name="successfulTests">
            <xsl:call-template name="total_successful_tests">
                <xsl:with-param name="auth" select="($auth)"/>
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </xsl:variable>
        <xsl:variable name="failedTests">
            <xsl:call-template name="total_failed_tests">
                <xsl:with-param name="auth" select="($auth)"/>
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </xsl:variable>
        <xsl:variable name="numberRootTestSuites" select="count(/ResultsSession/ExecutedTestsDetails/Total/Project//*[@root = 'true'])"/>
        <xsl:variable name="background">
            <xsl:choose>
                <xsl:when test="($failedTests) > 0">errorsingleborder</xsl:when>
                <xsl:otherwise>singleborder</xsl:otherwise>
            </xsl:choose>
        </xsl:variable>
        <xsl:call-template name="summary_header">
            <xsl:with-param name="isFunctional" select="($isFunctional)"/>
        </xsl:call-template>
        <table class="singleborder" width="{$width}" bordercolor="{$func_bdrcolor}"
            cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">                
                <xsl:if test="($test_suites_only) = 'true'">
                    <xsl:attribute name="cols">48% 13% 13% 13% 13%</xsl:attribute>
                </xsl:if>
                <xsl:if test="($test_suites_only) = 'false'">
                    <xsl:attribute name="cols">45% 11% 11% 11% 11% 11%</xsl:attribute>
                </xsl:if>
            </xsl:if>
            <tr>
                <td class="singleborder" bgcolor="{$func_bcolor}" width="45%" align="center">
                    <xsl:choose>
                        <xsl:when test="($test_suites_only) = 'false'">
                            <b><xsl:choose>
                                <xsl:when test="($isFunctional) = 'true'">
                                    <xsl:value-of select="$RES_PARAMETER_NAME" />
                                </xsl:when>
                                <xsl:otherwise>
                                    <xsl:value-of select="$RES_PARAMETER_IMPACTED" />
                                </xsl:otherwise>
                            </xsl:choose></b>
                        </xsl:when>
                        <xsl:otherwise>
                            <b><xsl:value-of select="$RES_PARAMETER_NAME2" /></b>
                        </xsl:otherwise>
                    </xsl:choose>
                </td>
                <td class="singleborder" bgcolor="{$func_bcolor}" align="center" width="11%">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_FAILED_TESTS" />
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_CHANGED_TESTS" />
                        </xsl:otherwise>
                    </xsl:choose></b>
                </td>
                <td class="singleborder" bgcolor="{$func_bcolor}" align="center" width="11%">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_SUCCESSFUL_TESTS" />
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_UNCHANGED_TESTS" />
                        </xsl:otherwise>
                    </xsl:choose></b>
                </td>
                <td class="singleborder" bgcolor="{$func_bcolor}" align="center" width="11%">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_TOTAL_TESTS" />
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_TOTAL_ASSETS" />
                        </xsl:otherwise>
                    </xsl:choose></b>
                </td>
                <td class="singleborder" bgcolor="{$func_bcolor}" align="center" width="11%">
                    <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_SUCCESS_PERCENT"/>
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_IMPACT_PERCENT"/>
                        </xsl:otherwise>
                    </xsl:choose></b>
                </td>
                <xsl:if test="($test_suites_only) = 'false'">
                    <td class="singleborder" bgcolor="{$func_bcolor}" align="center" width="11%">
                        <b><xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <xsl:value-of select="$RES_PARAMETER_TOTAL_TASKS"/>
                        </xsl:when>
                        <xsl:otherwise>
                            <xsl:value-of select="$RES_PARAMETER_TOTAL_CHANGES"/>
                        </xsl:otherwise>
                    </xsl:choose></b>
                    </td>
                </xsl:if>
            </tr>
            <xsl:if test="($numberRootTestSuites > 1) or ($test_suites_only = 'false')">
                <tr>
                    <td align="left" width="45%" class="{$background}">
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        <b><xsl:value-of select="$RES_PARAMETER_TOTAL"/></b>
                    </td>
                    <td width="11%" align="right" class="{$background}">
                        <xsl:value-of select="$failedTests" /><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    </td>
                    <td width="11%" align="right" class="{$background}">
                        <xsl:value-of select="$successfulTests" /><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    </td>
                    <td width="11%" align="right" class="{$background}">
                        <xsl:value-of select="$totalTests"/><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    </td>
                    <td width="11%" align="right" class="{$background}">
                        <xsl:variable name="numerator">
                            <xsl:choose>
                                <xsl:when test="($isFunctional) = 'true'">
                                    <xsl:value-of select="($successfulTests)"/>
                                </xsl:when>
                                <xsl:otherwise>
                                    <xsl:value-of select="($failedTests)"/>
                                </xsl:otherwise>
                            </xsl:choose>
                        </xsl:variable>
                        <xsl:call-template name="get_percent">
                            <xsl:with-param name="numerator" select="($numerator)"/>
                            <xsl:with-param name="denominator" select="($totalTests)"/>
                        </xsl:call-template>
                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    </td>
                    <xsl:if test="($test_suites_only) = 'false'">
                        <td width="11%" align="right" class="{$background}">
                            <xsl:choose>
                                <xsl:when test="($auth) = ''">
                                    <xsl:choose>
                                        <xsl:when test="($isFunctional) = 'true'">
                                            <xsl:value-of select="count(/ResultsSession/FunctionalTests/FuncViols/*[not(@supp='true')])"/>
                                        </xsl:when>
                                        <xsl:otherwise>
                                            <xsl:value-of select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[not(@supp='true')])"/>
                                        </xsl:otherwise>
                                    </xsl:choose>
                                </xsl:when>
                                <xsl:otherwise>
                                    <xsl:choose>
                                        <xsl:when test="($isFunctional) = 'true'">
                                            <xsl:value-of select="count(/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and not(@supp='true')])"/>
                                        </xsl:when>
                                        <xsl:otherwise>
                                            <xsl:value-of select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and not(@supp='true')])"/>
                                        </xsl:otherwise>
                                    </xsl:choose>
                                </xsl:otherwise>
                            </xsl:choose>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                        </td>
                    </xsl:if>
                </tr>
            </xsl:if>
            <xsl:variable name="hasTestsWithAssociations" select="count(/ResultsSession/ExecutedTestsDetails//Test/assoc) > 0"/>
            <xsl:variable name="hasTestsWithComments" select="count(/ResultsSession/ExecutedTestsDetails//Test[@comment != '']) > 0"/>
            <xsl:variable name="hasTestsWithScreenshots" select="count(/ResultsSession/ExecutedTestsDetails//Test//Screenshot) > 0"/>
            <xsl:variable name="testsHaveDetails" select="(($hasTestsWithAssociations) or ($hasTestsWithComments) or ($hasTestsWithScreenshots)) and (($isFunctional) = 'true')" />
            
            <xsl:variable name="hasFailedTestsWithAssociations" select="count(/ResultsSession/ExecutedTestsDetails//Test[@fail != '0']/assoc) > 0"/>
            <xsl:variable name="hasFailedTestsWithComments" select="count(/ResultsSession/ExecutedTestsDetails//Test[@comment != '' and @fail != '0']) > 0"/>
            <xsl:variable name="hasFailedTestsWithScreenshots" select="count(/ResultsSession/ExecutedTestsDetails//Test[@fail != '0']//Screenshot) > 0"/>
            <xsl:variable name="failedTestsHaveDetails" select="($hasFailedTestsWithAssociations) or ($hasFailedTestsWithComments) or ($hasFailedTestsWithScreenshots)" />
            
            <xsl:variable name="hasTestsToShow" select="(($failed_tests_only) = 'false') or ($failedTestsHaveDetails)" />
            <xsl:variable name="useExpandCollapse" select="($testsHaveDetails) and (($test_suites_only) = 'false') and ($hasTestsToShow) and (not(($report_type) = ($email_report))) and (not($report_format_mode='pdf'))" />
            <xsl:variable name="topTest" select="/ResultsSession/ExecutedTestsDetails/Total/Project//*[@root = 'true']" />

	    <xsl:choose>
            <xsl:when test="($test_suites_only) = 'false'">
            <tr>
                <td align="left" class="singleborder" style="padding-left:5px;">
                <xsl:if test="($test_suites_only) = 'true'">
                    <xsl:attribute name="colspan">5</xsl:attribute>
                </xsl:if>
                <xsl:if test="($test_suites_only) = 'false'">
                    <xsl:attribute name="colspan">6</xsl:attribute>
                </xsl:if>
                <table width="{$width}" bordercolor="{$func_bdrcolor}" cellpadding="0" cellspacing="0">
                    <xsl:if test="($report_format_mode='pdf')">                
                        <xsl:attribute name="cols">89% 11%</xsl:attribute>
                    </xsl:if>
                    <xsl:if test="($useExpandCollapse)">
                      <tr>
                        <td class="collapse_controls" colspan="2">
                            <a onmouseover="this.style.cursor='pointer'" onclick="expandCollapseAllDetails(false)"><xsl:value-of select="($RES_PARAMETER_COLLAPSE_ALL)" /></a>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                            <a onmouseover="this.style.cursor='pointer'" onclick="expandCollapseAllDetails(true)"><xsl:value-of select="($RES_PARAMETER_EXPAND_ALL)" /></a>
                            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                         </td>
                      </tr>
                    </xsl:if>
                    <xsl:for-each select="($topTest)">
                        <xsl:call-template name="func_test_info">
                            <xsl:with-param name="test" select="." />
                            <xsl:with-param name="testID" select="./@id" />
                            <xsl:with-param name="depth">0</xsl:with-param>
                            <xsl:with-param name="auth" select="($auth)"/>
                            <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                        </xsl:call-template>
                    </xsl:for-each>
		</table>
	      </td>
            </tr>
            </xsl:when>
            <xsl:otherwise>
                <xsl:for-each select="($topTest)">
                    <xsl:call-template name="func_test_info">
                        <xsl:with-param name="test" select="." />
                        <xsl:with-param name="testID" select="./@id" />
                        <xsl:with-param name="depth">0</xsl:with-param>
                        <xsl:with-param name="auth" select="($auth)"/>
                        <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                    </xsl:call-template>
                </xsl:for-each>
	    </xsl:otherwise>
            </xsl:choose>
        </table>
    </xsl:template>

    <!-- ================= summary_header ============================ -->
    <xsl:template name="summary_header">
        <xsl:param name="isFunctional"/>
    
    <table width='{$width}' border='0' cellpadding='0' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
       <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr>
        <td align="center"><div class="small_header">
            <xsl:choose>
                <xsl:when test="($isFunctional) = 'false'">
                    <xsl:value-of select="$RES_PARAMETER_ASSET_SUMMARY"/>
                </xsl:when>
                <xsl:when test="($toolName='Virtualize')">
                    <xsl:value-of select="$RES_PARAMETER_ACTION_SUITE_SUMMARY"/>
                </xsl:when>
                <xsl:otherwise>
                    <xsl:value-of select="$RES_PARAMETER_TEST_SUITE_SUMMARY" />
                </xsl:otherwise>
            </xsl:choose>
        </div></td>
    </tr>
    </table>    
        
    </xsl:template>

    <!-- =================  print a tests information  ============================ -->
    <xsl:template name="func_test_info">
        <xsl:param name="test" />
        <xsl:param name="testID" />
        <xsl:param name="depth" />
        <xsl:param name="auth" />
        <xsl:param name="isFunctional" />

        <xsl:variable name="width" select="($depth) * 20" />
        <xsl:variable name="widthPX" select="concat(($width),'px')" />
        <xsl:variable name="background" saxon:assignable="yes">singleborder</xsl:variable>
        <xsl:if test="($test_suites_only) = 'false'">    
           <saxon:assign name="background">no_error</saxon:assign>
        </xsl:if>
	<xsl:variable name="fontColor" saxon:assignable="yes">green</xsl:variable>
        
        <xsl:variable name="hasDetails" select="(($associations = 'true' and (count(./assoc) > 0 or (./@comment != ''))) or (count(.//Screenshot) > 0)) and (($isFunctional) = 'true')" />
        <xsl:variable name="detailsID" select="concat(($testID), '_details')" />
        
        <xsl:variable name="isFailed" saxon:assignable="yes">0</xsl:variable>
        <xsl:choose>
            <xsl:when test="($isFunctional) = 'true'">
                <saxon:assign name="isFailed" select="./@fail"/>
            </xsl:when>
            <xsl:otherwise>
                <saxon:assign name="isFailed" select="./@change"/>
            </xsl:otherwise>
        </xsl:choose>
        <xsl:if test="($isFailed) > 0">
            <xsl:if test="($failed_tests_only) = 'false'">
                <xsl:choose>
                    <xsl:when test="($test_suites_only) = 'false'">    
                        <saxon:assign name="background">error</saxon:assign>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="background">errorsingleborder</saxon:assign>
                    </xsl:otherwise>
	            </xsl:choose>
	        </xsl:if>
            <saxon:assign name="fontColor">red</saxon:assign>
        </xsl:if>
        <xsl:variable name="isSuite" saxon:assignable="yes"></xsl:variable>
        <xsl:for-each select="($test)">
            <saxon:assign name="isSuite" select="name() = 'TestSuite'" />
        </xsl:for-each>
        <xsl:choose>
            <xsl:when test="($isSuite) > 0 or ($depth) = 0">
                <xsl:for-each select="($test)">
                    <xsl:variable name="test_name">
                        <xsl:choose>
                            <xsl:when test="($depth) = 0 and ($isSuite) > 0 and ($test_suites_only) = 'true'">
                                <xsl:call-template name="parent_path_to_test">
                                    <xsl:with-param name="dirty_path" select="($testID)" />
                                </xsl:call-template>
                            </xsl:when>
                            <xsl:otherwise>
                                <xsl:call-template name="func_test_name">
                                    <xsl:with-param name="includePath" select="($depth) = 0"/>
                                    <xsl:with-param name="name" select="@name"/>
                                    <xsl:with-param name="testID" select="($testID)"/>
                                    <xsl:with-param name="testNode" select="."/>
                                </xsl:call-template>
                            </xsl:otherwise>
                        </xsl:choose>
                    </xsl:variable>
                    <xsl:variable name="totalSuccess">
                        <xsl:call-template name="total_success_sub_tests">
                            <xsl:with-param name="suite" select="." />
                            <xsl:with-param name="auth" select="($auth)" />
                            <xsl:with-param name="isFunctional" select="($isFunctional)" />
                        </xsl:call-template>
                    </xsl:variable>
                    <xsl:variable name="totalTests">
                        <xsl:call-template name="total_sub_tests">
                            <xsl:with-param name="suite" select="." />
                            <xsl:with-param name="isFunctional" select="($isFunctional)" />
                        </xsl:call-template>
                    </xsl:variable>
                    <xsl:variable name="totalFailed">
                        <xsl:call-template name="total_failed_sub_tests">
                            <xsl:with-param name="suite" select="." />
                            <xsl:with-param name="auth" select="($auth)" />
                            <xsl:with-param name="isFunctional" select="($isFunctional)" />
                        </xsl:call-template>
                    </xsl:variable>
                    <xsl:variable name="failed" select="($totalTests) - ($totalSuccess)"/>
                    <xsl:if test="($failed) > 0 and ($failed_tests_only) = 'false'">
                    <xsl:choose>
                        <xsl:when test="($test_suites_only) = 'false'">    
                            <saxon:assign name="background">error</saxon:assign>
                        </xsl:when>
                        <xsl:otherwise>
                            <saxon:assign name="background">errorsingleborder</saxon:assign>
                        </xsl:otherwise>
                    </xsl:choose>
                    </xsl:if>
                    <xsl:if test="($failed) > 0 or ($failed_tests_only) = 'false'">
                        <tr>
                            <xsl:choose>
                                <xsl:when test="($test_suites_only) = 'false'">
                                    <td align="left" colspan="2" style="padding-left:{$widthPX}">
                                        <xsl:if test="($depth) = 0 and ($isSuite) = 0">
                                            <xsl:attribute name="class"><xsl:value-of select="($background)" /></xsl:attribute>
                                        </xsl:if>
                                        <xsl:if test="($report_format_mode='pdf')">
                                           <xsl:call-template name="make_indentation">
                                              <xsl:with-param name="indentation" select="($depth)*4"/>
                                           </xsl:call-template>
                                        </xsl:if>
                                        <b><xsl:value-of select="($test_name)" /></b>
                                        <font class="gray">
                                            <xsl:text> [ </xsl:text>
                                            <xsl:choose>
                                                <xsl:when test="($isFunctional) = 'true'">
                                                    <xsl:value-of select="($totalSuccess)"/>
                                                </xsl:when>
                                                <xsl:otherwise>
                                                    <xsl:value-of select="($totalFailed)"/>
                                                </xsl:otherwise>
                                            </xsl:choose>
                                            <xsl:text> / </xsl:text>
                                            <xsl:value-of select="($totalTests)"/>
                                            <xsl:text> ]</xsl:text>
                                        </font>   
                                    </td>     
                                </xsl:when>
                                <xsl:otherwise>
                                    <td align="left" style="padding-left:{$widthPX}"
                                        class="{$background}">
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <xsl:if test="($report_format_mode='pdf')">
                                           <xsl:call-template name="make_indentation">
                                              <xsl:with-param name="indentation" select="($depth)*4"/>
                                           </xsl:call-template>
                                        </xsl:if>
                                        <xsl:value-of select="($test_name)" />
                                    </td>
                                    <td align="right" class="{$background}">
                                        <xsl:value-of select="($totalFailed)"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    </td>
                                    <td align="right" class="{$background}">
                                        <xsl:value-of select="($totalSuccess)"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    </td>
                                    <td align="right" class="{$background}">
                                        <xsl:value-of select="($totalTests)"/>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    </td>
                                    <td align="right" class="{$background}">
                                        <xsl:variable name="numerator">
                                            <xsl:choose>
                                                <xsl:when test="($isFunctional) = 'true'">
                                                    <xsl:value-of select="($totalSuccess)" />
                                                </xsl:when>
                                                <xsl:otherwise>
                                                    <xsl:value-of select="($totalFailed)" />
                                                </xsl:otherwise>
                                            </xsl:choose>
                                        </xsl:variable>
                                        <xsl:call-template name="get_percent">
                                            <xsl:with-param name="numerator" select="($numerator)"/>
                                            <xsl:with-param name="denominator" select="($totalTests)"/>
                                        </xsl:call-template>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                    </td>
                                </xsl:otherwise>
                            </xsl:choose>
                        </tr>
                    </xsl:if>
                </xsl:for-each>
            </xsl:when>
            <xsl:otherwise>
                <xsl:if test="($test_suites_only) = 'false'">
                    <xsl:if test="($isFailed) > 0 or ($failed_tests_only) = 'false'">
                        <xsl:variable name="associatedErrors">
                            <xsl:choose>
                                <xsl:when test="($auth) = ''">
                                    <xsl:choose>
                                        <xsl:when test="($isFunctional) = 'true'">
                                            <xsl:value-of select="count(/ResultsSession/FunctionalTests/FuncViols/*[@testCaseId=($testID) and not(@supp='true')])" />
                                        </xsl:when>
                                        <xsl:otherwise>
                                            <xsl:value-of select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@testCaseId=($testID) and not(@supp='true')])" />
                                        </xsl:otherwise>
                                    </xsl:choose>
                                </xsl:when>
                                <xsl:otherwise>
                                    <xsl:choose>
                                        <xsl:when test="($isFunctional) = 'true'">
                                            <xsl:value-of select="count(/ResultsSession/FunctionalTests/FuncViols/*[@testCaseId=($testID) and @auth=($auth) and not(@supp='true')])" />
                                        </xsl:when>
                                        <xsl:otherwise>
                                            <xsl:value-of select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@testCaseId=($testID) and @auth=($auth) and not(@supp='true')])" />
                                        </xsl:otherwise>
                                    </xsl:choose>
                                    
                                </xsl:otherwise>
                            </xsl:choose>
                        </xsl:variable>
                        <tr>
                            <td align="left" class="{$background}" style="padding-left:{$widthPX}">
                                <xsl:if test="($report_format_mode='pdf')">
                                    <xsl:call-template name="make_indentation">
                                       <xsl:with-param name="indentation" select="($depth)*4"/>
                                    </xsl:call-template>
                                </xsl:if>
                                <xsl:for-each select="($test)">
                                    <xsl:if test="($hasDetails) and (not(($report_type) = ($email_report)))">
                                        <span onclick="toggleTestDetails('{$detailsID}', this)" class="toggle_button" onmouseover="this.style.cursor='pointer'" >[-]</span>
                                    </xsl:if>
                                    <xsl:value-of select="@name" />
                                </xsl:for-each>
                            </td>
                            <td align="right" class="{$background}">
                                <font class="{$fontColor}">
                                    <b><xsl:value-of select="($associatedErrors)" /><xsl:value-of select="($nbsp)" disable-output-escaping="yes"/></b>
                                </font>
                            </td>
                        </tr>
                        <xsl:if test="($hasDetails)">
                            <xsl:call-template name="print_test_summary_details">
                                <xsl:with-param name="comment" select="./@comment" />
                                <xsl:with-param name="screenshots" select=".//Screenshot" />
                                <xsl:with-param name="detailsID" select="($detailsID)" />
                                <xsl:with-param name="depth" select="($depth) + 1" />
                            </xsl:call-template>
                        </xsl:if>
                    </xsl:if>
                </xsl:if>
            </xsl:otherwise>
        </xsl:choose>
        <xsl:if test="($test_suites_only) = 'false'">
            <xsl:for-each select="($test)">
                <xsl:choose>
                    <xsl:when test="$isFunctional = 'true'">
                        <xsl:for-each select="./Test[@total > 0] | ./TestSuite[@total > 0]">
                            <xsl:call-template name="func_test_info">
                                <xsl:with-param name="test" select="." />
                                <xsl:with-param name="testID" select="./@id" />
                                <xsl:with-param name="auth" select="($auth)"/>
                                <xsl:with-param name="depth" select="($depth) + 1" />
                                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                            </xsl:call-template>
                        </xsl:for-each>
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:for-each select="./Test[@changeTotal > 0] | ./TestSuite[@changeTotal > 0]">
                            <xsl:call-template name="func_test_info">
                                <xsl:with-param name="test" select="." />
                                <xsl:with-param name="testID" select="./@id" />
                                <xsl:with-param name="auth" select="($auth)"/>
                                <xsl:with-param name="depth" select="($depth) + 1" />
                                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                            </xsl:call-template>
                        </xsl:for-each>
                    </xsl:otherwise>
                </xsl:choose>
            

            </xsl:for-each>
        </xsl:if>
    </xsl:template>

    <!-- ==== print detail information for a single test under the test summary ==== -->
	<xsl:template name="print_test_summary_details">
        <xsl:param name="comment" />
        <xsl:param name="screenshots" />
        <xsl:param name="detailsID" />
        <xsl:param name="depth" />
        
        <xsl:variable name="width" select="($depth) * 20" />
        <xsl:variable name="widthPX" select="concat(($width),'px')" />

		<tr class="details_container" id="{$detailsID}">
			<td colspan="2" class="suite_details">
				<div class="suite_details" style="margin-left:{$widthPX}">

				     <table border="0" cellpadding="0" cellspacing="0">
				        <xsl:if test="($report_format_mode='pdf')">
   				           <xsl:if test="($depth &lt; 2)">
                              <xsl:attribute name="cols">2% 98%</xsl:attribute>                
                           </xsl:if>
   				           <xsl:if test="($depth = 2)">
                              <xsl:attribute name="cols">3% 97%</xsl:attribute>                
                           </xsl:if>
   				           <xsl:if test="($depth = 3)">
                              <xsl:attribute name="cols">4% 96%</xsl:attribute>                
                           </xsl:if>
   				           <xsl:if test="($depth = 4)">
                              <xsl:attribute name="cols">5% 95%</xsl:attribute>                
                           </xsl:if>
   				           <xsl:if test="($depth = 5)">
                              <xsl:attribute name="cols">6% 94%</xsl:attribute>                
                           </xsl:if>
   				           <xsl:if test="($depth > 5)">
                              <xsl:attribute name="cols">7% 93%</xsl:attribute>                
                           </xsl:if>
                        </xsl:if>
  				        <tr>
				        <xsl:if test="($report_format_mode='pdf')">
				           <td></td>
                        </xsl:if>

				        <xsl:if test="not($report_format_mode='pdf')">
					    <xsl:call-template name="print_screenshots">
					       <xsl:with-param name="screenshots" select="($screenshots)"/>
					       <xsl:with-param name="id" select="($detailsID)"/>
  					    </xsl:call-template>
                        </xsl:if>
						<xsl:if test="(($associations = 'true') and (($comment) != '' or count(./assoc) > 0))">
						    <td class="associations">
								<xsl:call-template name="associations"/>								
								<xsl:if test="($comment) != ''">
								  <b><xsl:value-of select="$RES_PARAMETER_COMMENT"/></b><br/>
								  <div class="test_comment"><xsl:value-of select="($comment)"></xsl:value-of></div>
								</xsl:if>
							</td>
						</xsl:if>
					</tr>	
					</table>
				</div>
			</td>
		</tr>
	</xsl:template>
	
	<!-- ================== print the screenshot(s) ================================ -->
	<xsl:template name="print_screenshots">
	   <xsl:param name="screenshots" />
	   <xsl:param name="id" />
	   
	   <xsl:choose>
	       <xsl:when test="count(($screenshots)) > 1">
	           <xsl:for-each select=".//Screenshot[1]"> <!-- put this in a template -->
                   <xsl:variable name="width" select="./@width" />
                   <xsl:variable name="height" select="./@height" />
                   <xsl:variable name="url" select="./@url" />
                   <td>
                       <div onclick="popupScreenshots('{$id}')" onmouseover="this.style.cursor='pointer';">
                           <img class="screenshot" width="{$width}" height="{$height}" src="{$url}" />
                       </div>
                   </td>
               </xsl:for-each>
               <script language="JavaScript">
                   <xsl:for-each select="($screenshots)">
                       <xsl:variable name="width" select="./@width"/>
                       <xsl:variable name="height" select="./@height"/>
                       <xsl:variable name="url" select="./@url"/>
                       <xsl:variable name="iteration" select="./@iteration"/>
                       <xsl:variable name="code">storeScreenshotData(
                            '<xsl:value-of select="($id)"/>',
                            '<xsl:value-of select="($url)"/>',
                            '<xsl:value-of select="($iteration)"/>',
                            <xsl:value-of select="($width)"/>,
                            <xsl:value-of select="($height)"/>);
                       </xsl:variable>
                       <xsl:value-of select="($code)"/>
                   </xsl:for-each>
               </script>
	       </xsl:when>
	       <xsl:otherwise>
	           <xsl:for-each select="($screenshots)">
		           <xsl:variable name="width" select="./@width" />
			       <xsl:variable name="height" select="./@height" />
			       <xsl:variable name="url" select="./@url" />
			       <td>
			           <div onclick="popupScreenshot('{$url}')" onmouseover="this.style.cursor='pointer';">
			               <img class="screenshot" width="{$width}" height="{$height}" src="{$url}" />
			           </div>
			       </td>
		       </xsl:for-each>
	       </xsl:otherwise>
	   </xsl:choose>
	</xsl:template>

    <!-- ================== format the associations ================================ -->
    <xsl:template name="format_association_into_line">
        <xsl:param name="associations" />
        
        <xsl:variable name="line" select="substring-before($associations, ';')" />
        <xsl:choose>
            <xsl:when test="$line != ''">
	            <xsl:call-template name="format_association_line">
	                <xsl:with-param name="line" select="$line" />
	            </xsl:call-template>
	            <xsl:variable name="next_line" select="substring-after($associations, ';')" />
	            <xsl:if test="$next_line != ''">
	               <xsl:call-template name="format_association_into_line">
	                   <xsl:with-param name="associations" select="$next_line"/>
	               </xsl:call-template>
	            </xsl:if>
            </xsl:when>
            <xsl:when test="$associations != ''">
                <xsl:call-template name="format_association_line">
                    <xsl:with-param name="line" select="$associations" />
                </xsl:call-template>
            </xsl:when>
        </xsl:choose>
    </xsl:template>
    
    <!-- ================== format a single association name/value pair ============ -->
    <xsl:template name="format_association_line">
        <xsl:param name="line" />
        
        <xsl:variable name="name" select="substring-before($line, ':')" />
        <xsl:variable name="value" select="substring-after($line, ':')" />
        <b><xsl:value-of select="$name" /><xsl:text>:</xsl:text></b><xsl:value-of select="$value" /><br/>
    </xsl:template>

    <!-- ================== get percentage value =================================== -->
    <xsl:template name="get_percent">
        <xsl:param name="numerator"/>
        <xsl:param name="denominator"/>
        
        <xsl:choose>
            <xsl:when test="($denominator) = 0">
                <xsl:text>0</xsl:text>
            </xsl:when>
            <xsl:otherwise>
                <xsl:value-of select="floor((($numerator) div ($denominator))*100)"/>
            </xsl:otherwise>
        </xsl:choose>
        <xsl:text>%</xsl:text>
    </xsl:template>

    <!-- =================  print details of functional errors ====================== -->
    <xsl:template name="func_summary_details">
       <xsl:param name="auth"/>
       <xsl:param name="authid"/>
       <xsl:param name="isFunctional"/>

       <xsl:variable name="author_func_history" select="count(/ResultsSession/FunctionalTests/History/Graph[@id=$func_tasks_graph_id]/Authors/Author[@name = $auth]/X)"/>

       <!-- functional history graph -->
       <xsl:if test="($generate_graphs = 'true') and (($author_func_history) > 0) and (($isFunctional) = 'true')">
          <tr><td colspan="3">
          <xsl:call-template name="generate_graph">
             <xsl:with-param name="graph" select="/ResultsSession/FunctionalTests/History/Graph[@id=$func_tasks_graph_id]"/>
             <xsl:with-param name="auth" select="$auth"/>
             <xsl:with-param name="img_name" select="concat('func_',$authid,'_',$org_time)"/>
          </xsl:call-template>
          <br/>
          </td></tr>       
       </xsl:if>
	   <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
       <xsl:call-template name="func_summary_details_by_test">
          <xsl:with-param name="auth"  select="$auth"/>
          <xsl:with-param name="authid"  select="$authid"/>
          <xsl:with-param name="isFunctional" select="($isFunctional)"/>
       </xsl:call-template>
       </xsl:if>
    </xsl:template>

    <!-- =================  details for each test case ============================== -->
    <xsl:template name="func_test_details">
        <xsl:param name="topTest" />
        <xsl:param name="auth" />
        <xsl:param name="isFunctional"/>
        <xsl:for-each select="$topTest">
            <xsl:variable name="testID" select="@id" />
            <xsl:variable name="associatedErrors" saxon:assignable="yes"/>
            <xsl:choose>
                <xsl:when test="($isFunctional) = 'true'">
                    <saxon:assign name="associatedErrors" select="count(/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and @testCaseId=($testID)])"/>                    
                </xsl:when>
                <xsl:otherwise>
                    <saxon:assign name="associatedErrors" select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and @testCaseId=($testID)])"/>
                </xsl:otherwise>
            </xsl:choose>
            <xsl:if test="(($associatedErrors) > 0)">
                <tr>
                    <td style="padding-left:10px;padding-right:10px" colspan="3">
                        <b>
                            <xsl:call-template name="func_test_name">
                                <xsl:with-param name="includePath" select="true()"/>
                                <xsl:with-param name="name" select="@name"/>
                                <xsl:with-param name="testID" select="($testID)"/>
                                <xsl:with-param name="testNode" select="."/>
                            </xsl:call-template>
                        </b>
                    </td>
                </tr>
                <xsl:variable name="allEntries" saxon:assignable="yes" />
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                        <saxon:assign name="allEntries" select="/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and @testCaseId=($testID)]"/>
                    </xsl:when>
                    <xsl:otherwise>
                        <saxon:assign name="allEntries" select="/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and @testCaseId=($testID)]"/>
                    </xsl:otherwise>
                </xsl:choose>
                <xsl:for-each select="($allEntries)">
                    <xsl:variable name="violationId">
                        <xsl:value-of select="($testID)" />:<xsl:value-of select="position()" />
                    </xsl:variable>
                    <xsl:variable name="rule" select="@rule" />
                    <xsl:variable name="sev" select="@sev" />
                    
                    <tr>
                        <td style="padding-left:10px">
                            <xsl:variable name="ln" select="@ln" />
                            <xsl:if test="not($ln = '-1')">
                                <font class="gray">
                                    <xsl:value-of select="($ln)" />:
                                </font>
                            </xsl:if>
                        </td>
                        <td>
                            <xsl:variable name="details" select="@violationDetails"/>
                            <xsl:choose>
                                <xsl:when test="($details) and not(($report_type) = ($email_report))">
                                    <xsl:element name="a">
                                    <xsl:attribute saxon:disable-output-escaping="yes" name="href">javascript:showDetails('<xsl:value-of select="$time"/>', 'details<xsl:value-of select="$violationId"/>')</xsl:attribute>
 	                                	<xsl:value-of select="@msg" />
 	                                	<xsl:element name="input">
 	                                	<xsl:attribute name="type">hidden</xsl:attribute>
 	                                	<xsl:attribute saxon:disable-output-escaping="yes" name="id">details<xsl:value-of select="$violationId"/></xsl:attribute>
 	                                	<xsl:attribute name="value"><xsl:value-of select="$details"/></xsl:attribute>
                                        </xsl:element>
                                    </xsl:element>
                                    
                                    <xsl:variable name="rev" select="@rev"/>
                                    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <font class="gray"><xsl:value-of select="($rev)"/></font>
                                    </xsl:if>
                                </xsl:when>
                                <xsl:otherwise>
                                    <xsl:value-of select="@msg" />
                                    <xsl:variable name="rev" select="@rev"/>
                                    <xsl:if test="(string-length($rev) > 0) and not($rev = 'unknown.revision')">
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <font class="gray"><xsl:value-of select="$RES_PARAMETER_REVISION"/></font>
                                        <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                                        <font class="gray"><xsl:value-of select="($rev)"/></font>
                                    </xsl:if>
                                </xsl:otherwise>
                            </xsl:choose>
                        </td>
                        <td style="padding-right:10px" align="right">
                            <xsl:variable name="requestTrafficTime" select="@requestTrafficTime" />
                            <xsl:variable name="responseTrafficTime" select="@responseTrafficTime" />
                            <xsl:variable name="requestTrafficBody" select="@requestTrafficBody" />
                            <xsl:variable name="responseTrafficBody" select="@responseTrafficBody" />
                            <xsl:variable name="requestTrafficHeaders" select="@requestTrafficHeaders" />
                            <xsl:variable name="responseTrafficHeaders" select="@responseTrafficHeaders" />
                            <xsl:if test="not(($report_type) = ($email_report)) and ($requestTrafficTime) and ($responseTrafficTime) and ($requestTrafficBody) and ($responseTrafficBody)">
                            	<xsl:element name="a">
                            	<xsl:attribute saxon:disable-output-escaping="yes" name="href">javascript:showTrafficLog('requestHeader<xsl:value-of select="$violationId"/>', 'requestBody<xsl:value-of select="$violationId"/>', 'responseHeader<xsl:value-of select="$violationId"/>', 'responseBody<xsl:value-of select="$violationId"/>', '<xsl:value-of select="$time"/>', '<xsl:value-of select="$requestTrafficTime"/>', '<xsl:value-of select="$responseTrafficTime"/>')</xsl:attribute>
                                <xsl:value-of select="($RES_PARAMETER_VIEW_TRAFFIC)"/>
                                </xsl:element>
                                <input type="hidden" id="requestHeader{$violationId}" value="{$requestTrafficHeaders}"/>
                                <input type="hidden" id="requestBody{$violationId}" value="{$requestTrafficBody}"/>
                                <input type="hidden" id="responseHeader{$violationId}" value="{$responseTrafficHeaders}"/>
                                <input type="hidden" id="responseBody{$violationId}" value="{$responseTrafficBody}"/>
                            </xsl:if>
                        </td>                        
                    </tr>
                    <xsl:call-template name="insure_stack_trace"/>
                </xsl:for-each>

            </xsl:if>

            <xsl:for-each select="($topTest)/Test">
                <xsl:call-template name="func_test_details">
                    <xsl:with-param name="topTest" select="." />
                    <xsl:with-param name="auth" select="($auth)" />
                    <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                </xsl:call-template>
            </xsl:for-each>
        </xsl:for-each>
    </xsl:template>

    <!-- =================  func summary_details_by_file ============================ -->
    <xsl:template name="func_summary_details_by_test">
        <xsl:param name="auth" />
        <xsl:param name="authid" />
        <xsl:param name="isFunctional" />

        <xsl:variable name="totErrs" select="tmp" saxon:assignable="yes" />
        <xsl:choose>
            <xsl:when test="($isFunctional) = 'true'">
                <saxon:assign name="totErrs"
                    select="count(/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and not(@supp='true')])" />
            </xsl:when>
            <xsl:otherwise>
                <saxon:assign name="totErrs"
                    select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and not(@supp='true')])" />
            </xsl:otherwise>
        </xsl:choose>
        
        <xsl:if test="($totErrs > 0)">                             
	        <tr>
			   	<xsl:variable name="message" select="$RES_PARAMETER_TOTAL_CHANGES" saxon:assignable="yes"/>
			   	<xsl:variable name="anchor" saxon:assignable="yes" select="concat('change_',$authid)"/>    		    				    
			    <xsl:if test="($isFunctional) = 'true'">
			    	<saxon:assign name="anchor" select="concat('func_',$authid)"/>
			    	<saxon:assign name="message" select="$RES_PARAMETER_TOTAL_TASKS"/>
			   	</xsl:if>   			                  
		        <xsl:call-template name="details_table_auth_header">
		    		<xsl:with-param name="auth" select="$auth"/>
		    		<xsl:with-param name="number" select="$totErrs"/>    		
					<xsl:with-param name="message" select="$message"/>
					<xsl:with-param name="colspan" select="2"/>
					<xsl:with-param name="anchor" select="$anchor"/>
		   	  	</xsl:call-template>
	   
		    </tr>                   
        </xsl:if>

        <xsl:variable name="tmp_file_name" select="empty"
            saxon:assignable="yes" />

        <!-- by test suite... -->
        <tr>            
    	    <td align="left" colspan="3" >
   			<table class="doubleborder" bordercolor="{$func_bdrcolor}" aligh="center" width="100%" rules="none" cellpadding='0' cellspacing='0'>
   			<xsl:if test="($report_format_mode='pdf')">                                
                <xsl:attribute name="cols">7% 63% 30%</xsl:attribute>                
            </xsl:if>    	           
        <xsl:for-each select="/ResultsSession/ExecutedTestsDetails//Test">
            <xsl:call-template name="func_test_details">
                <xsl:with-param name="topTest" select="." />
                <xsl:with-param name="auth" select="($auth)" />
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
        </xsl:for-each>
        	</table>
            </td>
        </tr>

        <xsl:if test="($totErrs > 0)">
            <tr>
                <td colspan="3">
                    <br />
                </td>
            </tr>
        </xsl:if>

    </xsl:template>

    <!-- =================  functional tests auth list ============================ -->
    <xsl:template name="func_author_list">    
        <xsl:param name="isFunctional" />
        <xsl:for-each select="/ResultsSession/Authors/Author">
    
            <xsl:call-template name="func_author_info">
                <xsl:with-param name="auth" select="@name"/>
                <xsl:with-param name="authid" select="@id"/>
                <xsl:with-param name="authidx" select="position()"/>
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>

       </xsl:for-each> 
    </xsl:template>

    <!-- =================  functional tests auth info ============================ -->
    <xsl:template name="func_author_info">
        <xsl:param name="auth" />
        <xsl:param name="authid" />
        <xsl:param name="authidx" />
        <xsl:param name="isFunctional" />

        <xsl:variable name="author_cs_violations"
            select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])" />
        <xsl:variable name="author_change_impacts"
            select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and not(@supp='true')])" />
        <xsl:variable name="author_func_violations"
            select="count(/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and not(@supp='true')])" />
        <xsl:variable name="author_exec_violations"
            select="count(/ResultsSession/Exec/ExecViols/ExecViol[@auth=($auth)])" />
        <xsl:variable name="author_tcases"
            select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)" />
        <xsl:variable name="author_recommended_errors"
            select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true') and @urgent='true'])" />
            
        <xsl:variable name="author_all_tasks"
            select="($author_cs_violations) + ($author_tcases) + ($author_exec_violations) + ($author_func_violations) + ($author_change_impacts)" />

        <xsl:variable name="link_class" saxon:assignable="yes">blue_link</xsl:variable>
        <xsl:variable name="font_class" saxon:assignable="yes">blue</xsl:variable>

        <xsl:if test="(($author_func_violations = 0) and ($isFunctional = 'true')) or (($author_change_impacts = 0) and ($isFunctional = 'false'))">
            <saxon:assign name="link_class">green_link</saxon:assign>
            <saxon:assign name="font_class">green</saxon:assign>
        </xsl:if>
        <tr>
            <td class="singleborder" align="left">
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <xsl:if test="($author_all_tasks) > 0">
                    <xsl:variable name="prefix_type" saxon:assignable="yes"/>
                    <xsl:choose>
                        <xsl:when test="($isFunctional) = 'true'">
                            <saxon:assign name="prefix_type">func_</saxon:assign>
                        </xsl:when>
                        <xsl:otherwise>
                            <saxon:assign name="prefix_type">change_</saxon:assign>
                        </xsl:otherwise>
                    </xsl:choose>
                    <xsl:if test="(($dev_reports) = 'true') and not(($report_type) = ($email_report))">

                        <xsl:variable name="author_html"
                            select="concat($dev_reports_prefix,$authid,'.html#',$prefix_type,$authid)" />
                        <xsl:variable name="href" saxon:assignable="yes"
                            select="concat('javascript:openWin(',$qt,$author_html,$qt,')')" />
                        <xsl:if test="($report_type) = ($tcm_report)">
                           <xsl:variable name="dev_rep_name" select="concat($dev_reports_prefix,$authid,'.html')"/>
                           <saxon:assign name="href" select="concat('javascript:openDevReport(',$qt,$dev_rep_name,$qt,')')"/>
                        </xsl:if>
                        <xsl:call-template name="standard_link_ref">
                            <xsl:with-param name="href"
                                select="($href)" />
                            <xsl:with-param name="label"
                                select="($auth)" />
                            <xsl:with-param name="class"
                                select="($link_class)" />
                        </xsl:call-template>
                    </xsl:if>
                    <xsl:if
                        test="(($dev_errors) = 'true') and ((($dev_reports) = 'false') or (($report_type) = ($email_report)))">
                        <a class="{$link_class}" href="#{$prefix_type}{$authid}">
                            <xsl:value-of select="($auth)" />
                        </a>
                    </xsl:if>
                    <xsl:if
                        test="(($dev_errors) = 'false') and (($dev_reports = 'false') or (($report_type) = ($email_report)))">
                        <font class="{$font_class}">
                            <xsl:value-of select="($auth)" />
                        </font>
                    </xsl:if>
                </xsl:if>
                <xsl:if test="not(($author_all_tasks) > 0)">
                    <font class="{$font_class}">
                        <xsl:value-of select="($auth)" />
                    </font>
                </xsl:if>
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
            </td>
            <!-- NYI Functional Suppressions
            <td align="right">
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <xsl:value-of select="($author_cs_supp)" />
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
            </td> -->
            <!-- NYI Functional Test history
            <xsl:if
                test="count(/ResultsSession/FunctionalTests/History/Author) > 0">
                <td align="right">
                    <xsl:value-of select="($nbsp)"
                        disable-output-escaping="yes" />

                    <xsl:call-template
                        name="format_author_total_delta">
                        <xsl:with-param name="delta"
                            select="/ResultsSession/FunctionalTests/History/Author[@name=($auth)]/Delta" />
                    </xsl:call-template>

                    <xsl:value-of select="($nbsp)"
                        disable-output-escaping="yes" />
                </td>
            </xsl:if> -->
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                        <xsl:value-of select="($author_func_violations)" />
                    </xsl:when>
                    <xsl:otherwise>
                        <xsl:value-of select="($author_change_impacts)" />
                    </xsl:otherwise>
                </xsl:choose>
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
            </td>
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <xsl:choose>
                    <xsl:when test="($isFunctional) = 'true'">
                         <xsl:value-of select="results:getTotalValue(/ResultsSession/ExecutedTestsDetails/Total/@authFail,$authidx)" />
                    </xsl:when>
                    <xsl:otherwise>
                         <xsl:value-of select="results:getTotalValue(/ResultsSession/ExecutedTestsDetails/Total/@authChange,$authidx)" />
                    </xsl:otherwise>
                </xsl:choose>
               
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <!-- xsl:call-template name="total_failed_tests">
                    <xsl:with-param name="auth" select="($auth)"/>
                </xsl:call-template-->
            </td>
            <!-- NYI Recommended errors
            <td align="right">
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
                <xsl:value-of select="($author_recommended_errors)" />
                <xsl:value-of select="($nbsp)"
                    disable-output-escaping="yes" />
            </td> -->
        </tr>
        <!-- TODO remove? /xsl:if -->
    </xsl:template>
    
    <!-- =================  print functional error details for each author ===== -->
    <xsl:template name="func_error_details">    
        <xsl:param name="isFunctional"/>
       <xsl:for-each select="/ResultsSession/Authors/Author">
            <br />
            <table width='{$width}' border='0' bordercolor='{$func_bdrcolor}'
                cellpadding='0' cellspacing='0'>
                <xsl:if test="($report_format_mode='pdf')">                                
                    <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>                
                </xsl:if>
                <xsl:call-template name="func_summary_details_by_test">
                    <xsl:with-param name="auth" select="@name"/>
                    <xsl:with-param name="authid" select="@id"/>
                    <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                </xsl:call-template>
            </table>
       </xsl:for-each> 
    </xsl:template>
    
    <!-- ==================  print result details with traffic ============================ -->
    <xsl:template name="func_test_result_details">
        <xsl:param name="topTest" />
        <xsl:param name="auth" />
        <xsl:variable name="testName" select="$topTest/@name" />
        <xsl:variable name="testId" select="@id" />
        
        <xsl:variable name="iterationCount" select="count(FunctionalResultsDetails/DetailedTestResult/Iteration)" />
        <tr>
            <td colspan="2">
                <xsl:call-template name="func_test_name">
                    <xsl:with-param name="includePath" select="true()"/>
                    <xsl:with-param name="name" select="$testName"/>
                    <xsl:with-param name="testID" select="@id"/>
                    <xsl:with-param name="testNode" select="."/>
                </xsl:call-template>
            </td>
            <td align="right" nowrap="nowrap">
                <xsl:if test="$iterationCount > 0">
                    <a href="javascript:showTrafficLogWithIterations('{$testId}', '{$iterationCount}', '{$time}')">
                        <xsl:value-of select="($RES_PARAMETER_VIEW_TRAFFIC)"/>
                    </a>
                    <xsl:for-each select="FunctionalResultsDetails/DetailedTestResult/Iteration">
                        <xsl:variable name="requestTraffic" select="@request" />
                        <xsl:variable name="responseTraffic" select="@response" />
                        <!-- <input type="hidden" id="iterationId{position()}" value="$iterationId"/> -->
                        <input type="hidden" id="executionTimeIterationId{position()}_{$testId}" value="{@execTime}"/>
                        <input type="hidden" id="requestIterationId{position()}_{$testId}" value="{@request}"/>
                        <input type="hidden" id="responseIterationId{position()}_{$testId}" value="{$responseTraffic}"/>
                    </xsl:for-each>
                </xsl:if>
                <xsl:if test="not($iterationCount > 0)">
                    <xsl:value-of select="($RES_PARAMETER_RESULT_NA)"/>
                </xsl:if>
            </td>
        </tr>
        
    </xsl:template>
    
    <!-- ==================  print functional ============================ -->
    <xsl:template name="display_functional">
        <xsl:param name="isFunctional"/>
    
        <!-- print functional tests header -->
        <xsl:if test="(($functional > 0) and ($isFunctional = 'true')) or (($change_advisor > 0) and ($isFunctional = 'false'))">
            <br/>
            <xsl:call-template name="func_header">
                <xsl:with-param name="isFunctional" select="($isFunctional)" />
            </xsl:call-template>
            
            <xsl:if test="($isFunctional) = 'true'">
                <xsl:if test="($generate_graphs = 'true')">
                   <xsl:if test="($func_tc_history) > 0">
                      <br/>
                      <xsl:call-template name="generate_graph">
                         <xsl:with-param name="graph" select="/ResultsSession/FunctionalTests/History/Graph[@id=$func_testcases_graph_id]"/>
                         <xsl:with-param name="img_name" select="concat('func_tc_',$org_time)"/>
                      </xsl:call-template>
                   </xsl:if>
                   <xsl:if test="($func_history) > 0">
                      <br/>
                      <xsl:call-template name="generate_graph">
                         <xsl:with-param name="graph" select="/ResultsSession/FunctionalTests/History/Graph[@id=$func_tasks_graph_id]"/>
                         <xsl:with-param name="img_name" select="concat('func_',$org_time)"/>
                      </xsl:call-template>    
                   </xsl:if>
                </xsl:if>
            </xsl:if>
            
            
            <!-- funtional tests summary -->
            <br/>
            <xsl:call-template name="func_tests_summary">
                <xsl:with-param name="auth"></xsl:with-param>
                <xsl:with-param name="isFunctional" select="($isFunctional)"/>
            </xsl:call-template>
            
            <xsl:if test="not($send_links_only_mode = $trends) or not(($report_type) = ($email_report))">
            
            <xsl:if test="($authors_details) = 'true'">
            
                <br/>
                <xsl:if test="(($func_errors_nmb > 0) and ($isFunctional = 'true')) or (($change_impacts_nmb > 0) and ($isFunctional = 'false'))">
                    <xsl:call-template name="func_authors_summary">
                        <xsl:with-param name="isFunctional" select="($isFunctional)" />
                    </xsl:call-template>
                </xsl:if>
            
                <!-- print functional errors for each author -->
                <xsl:if test="($dev_errors) = 'true'">
                    <xsl:call-template name="func_error_details">
                        <xsl:with-param name="isFunctional" select="($isFunctional)"/>
                    </xsl:call-template>
                </xsl:if>
            
            </xsl:if>
            
            <xsl:variable name="detailsCount" select="count(/ResultsSession/ExecutedTestsDetails//Test/FunctionalResultsDetails//Iteration)" />
            <xsl:if test="$detailsCount > 0">
                <table width='{$width}' border='0' bordercolor='{$func_bdrcolor}'
                    cellpadding='0' cellspacing='0'>
                    <xsl:if test="($report_format_mode='pdf')">
                        <xsl:attribute name="cols">33% 33% 34%</xsl:attribute>
                    </xsl:if>
                    <tr>
                        <td  colspan="2" bgcolor="{$func_bcolor}">
                            <b><xsl:value-of select="($RES_PARAMETER_TEST_TRAFFIC)"/></b>
                        </td>
                        <td align="right" bgcolor="{$func_bcolor}" nowrap="nowrap">
                            <a class="red_link" href="#top">^</a>
                        </td>
                    </tr>
                    <xsl:for-each select="/ResultsSession/ExecutedTestsDetails//Test">
                        <xsl:call-template name="func_test_result_details">
                            <xsl:with-param name="topTest" select="." />
                            <xsl:with-param name="auth" />
                        </xsl:call-template>
                    </xsl:for-each>
                        
                </table>
            </xsl:if>
            </xsl:if>
        </xsl:if>
    </xsl:template>

	
	
	
	
	
	
	
	
	
    <!--xsl:include href="res_goals.xsl" /-->
	<!-- =================  print build errors menu ============================ -->
    
    <xsl:template name="display_goals_menu">
    
    <xsl:if test="($goals) > 0">
    <xsl:call-template name="display_linked_menu_item">
  	 <xsl:with-param name="text" select="$RES_PARAMETER_GOALS" />
     <xsl:with-param name="link" select="'#goals_hd'" />
    </xsl:call-template>           
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print goals ============================ -->
    
    <xsl:template name="display_goals">
    
    <xsl:if test="($goals) > 0">
    <br/>
    <xsl:call-template name="goals_header"/>
    
    <xsl:if test="($generate_graphs = 'true')">
        <xsl:if test="($goals_history) > 0">
        <br/>
            <xsl:call-template name="generate_graph">
                <xsl:with-param name="graph" select="/ResultsSession/Goals/History/Graph[@id=$goals_graph_id]"/>
                <xsl:with-param name="img_name" select="concat('goals_',$org_time)"/>
            </xsl:call-template>
        </xsl:if>
    </xsl:if>
    <br/>    
    <xsl:call-template name="goals_summary"/>
    <br/>
    
    </xsl:if>

    </xsl:template>    
    
    <!-- =================  print goals header ============================ -->
    
    <xsl:template name="goals_header">
        <a name="goals_hd"/>
        <table width="{$width}" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
            </xsl:if>
            <tr>               
                <td width="15%"></td>
                <td align="center">                    
                    <div class="header" ><xsl:value-of select="$RES_PARAMETER_GOALS"/></div>
                </td>
                <td width="15%" align="right" valign="bottom">
	  	           <xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
                      <xsl:call-template name="back_to_top"/>
                   </xsl:if>
   		           <saxon:assign name="first_back_to_top">false</saxon:assign>
                </td>
            </tr>
        </table>
    </xsl:template>
       
    <!-- =================  print goals summary ============================ -->
    
    <xsl:template name="goals_summary">
    
        <table class="singleborder" width='{$width}' bordercolor='{$goals_bdrcolor}' cellpadding='0' cellspacing='0'>
            <xsl:if test="($report_format_mode='pdf')">
        
                <xsl:if test="$goals_history > 0">
                    <xsl:attribute name="cols">60% 20% 20%</xsl:attribute>
                </xsl:if>
                <xsl:if test="$goals_history = 0">
                    <xsl:attribute name="cols">50% 50%</xsl:attribute>            
                </xsl:if>
             </xsl:if>
        
            <tr bgcolor="{$goals_bcolor}">
                <td class="singleborder" width="50%" align="center">
                    <b><xsl:value-of select="$RES_PARAMETER_GOAL_NAME"/></b><br/>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>
                
                <td class="singleborder" align='center'>
                    <xsl:if test="$goals_history > 0">
                        <xsl:attribute name="colspan">2</xsl:attribute>
                    </xsl:if>
                    <b><xsl:value-of select="$RES_PARAMETER_RECOMMENDED_TASKS"/></b><br/>
    
                    <xsl:if test="$goals_history > 0">
                        <xsl:value-of select="$RES_PARAMETER_DELTA_TOTAL"/><xsl:value-of 
                        select="($nbsp)" disable-output-escaping="yes"/>/<xsl:value-of 
                        select="($nbsp)" disable-output-escaping="yes"/>
                    </xsl:if>
                    <xsl:value-of select="$RES_PARAMETER_TOTAL_LOWERCASE"/>
                </td>
            </tr>
            <xsl:call-template name="goals_list"/>
        </table>
    
    </xsl:template>
    
    <!-- =================  print goals list ============================ -->
    
    <xsl:template name="goals_list">
        
        <xsl:for-each select="/ResultsSession/Goals/Goal[@active = 'true']">
        
        <tr>
            <td class="singleborder" align="left">
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            <xsl:value-of select="@name"/>
            <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   

            <xsl:if test="$goals_history > 0">
                <td class="singleborder" align="right">
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:call-template name="format_delta_position">
                        <xsl:with-param name="delta" select="/ResultsSession/Goals/History/Graph[@id=$goals_graph_id]/Total/Delta"/>
                        <xsl:with-param name="position" select="position()-1"/>
                    </xsl:call-template>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>   
            </xsl:if>
    
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="@tsks"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
        </tr>        
        
        </xsl:for-each>
                
        <tr>
            <td class="singleborder" align="left">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <b><xsl:value-of select="($RES_PARAMETER_TOTAL)"/></b>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>
            <xsl:if test="$goals_history > 0">
                <td class="singleborder" align="right">
                    
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                    <xsl:call-template name="format_delta_position">
                        <xsl:with-param name="delta" select="/ResultsSession/Goals/History/Graph[@id=$goals_graph_id]/Total/Delta"/>
                        <xsl:with-param name="position" select="count(/ResultsSession/Goals/Goal[@active = 'true'])"/>
                    </xsl:call-template>
                    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                </td>   
            </xsl:if>
    
            <td class="singleborder" align="right">
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
                <xsl:value-of select="/ResultsSession/Goals/@tsks"/>
                <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
            </td>   
        </tr>
  
    </xsl:template>         
     
	
	
	
	
	
	
	
	
	
    <!--xsl:include href="res_statistics.xsl" /-->
	<!-- =================  print build errors menu ============================ -->
    
    <xsl:template name="display_statistics_menu">
    
	    
    
    <xsl:if test="($statistics) > 0 and ($generate_graphs = 'true')">
    <xsl:call-template name="display_linked_menu_item">
	<xsl:with-param name="text">STATISTICS</xsl:with-param>
     <xsl:with-param name="link" select="'#statistics_hd'" />
    </xsl:call-template>
    </xsl:if>
    
    </xsl:template>

    <!-- =================  print statistics ============================ -->
    
    <xsl:template name="display_statistics">
    
    <xsl:if test="($statistics) > 0 and ($generate_graphs = 'true')">
    <br/>
    <xsl:call-template name="statistics_header"/>
    
    <xsl:if test="($memory_stats_history) > 0">
    <br/>
        <xsl:call-template name="generate_graph">
            <xsl:with-param name="graph" select="/ResultsSession/Statistics/History/Graph[@id=$memory_session_statistics]"/>
            <xsl:with-param name="img_name" select="concat('mem_stats_',$org_time)"/>
        </xsl:call-template>
    </xsl:if>
    <xsl:if test="($time_stats_history) > 0">
    <br/>
        <xsl:call-template name="generate_graph">
            <xsl:with-param name="graph" select="/ResultsSession/Statistics/History/Graph[@id=$time_session_statistics]"/>
            <xsl:with-param name="img_name" select="concat('time_stats_',$org_time)"/>
        </xsl:call-template>
    </xsl:if>
    <br/>
    
    </xsl:if>

    </xsl:template>    
    
    <!-- =================  print statistics header ============================ -->
    
    <xsl:template name="statistics_header">
        <a name="statistics_hd"/>
        <table width="{$width}" cellpadding="0" cellspacing="0">
            <xsl:if test="($report_format_mode='pdf')">
                <xsl:attribute name="cols">15% 70% 15%</xsl:attribute>
            </xsl:if>
            <tr>               
                <td width="15%"></td>
                <td align="center">
                    <div class="header">
                        STATISTICS
                    </div>
                </td>
                <td width="15%" align="right" valign="bottom">
           	  	   <xsl:if test="not($report_type = $email_report) and ($first_back_to_top = 'false')">
                      <xsl:call-template name="back_to_top"/>
                   </xsl:if>
            	   <saxon:assign name="first_back_to_top">false</saxon:assign>
                </td>
            </tr>
        </table>
    </xsl:template>
	
	
	
	
	
	
	
	
	
	
    
    <!-- ==============  Generate HTML report for manager  ====================  -->               
    <xsl:template match="/">
    <xsl:if test="($report_format_mode='text')">
        <saxon:assign name="nbsp"><xsl:text xml:space="preserve"> </xsl:text></saxon:assign>        
    </xsl:if>
    <xsl:if test="($report_format_mode='pdf')">
        <saxon:assign name="nbsp"><xsl:value-of select="concat('&amp;','#xA0;')"/></saxon:assign>        
        <saxon:assign name="copy"><xsl:value-of select="concat('&amp;','#xA9;')"/></saxon:assign>
    </xsl:if>
 	<saxon:assign name="first_back_to_top">true</saxon:assign>

    <xsl:call-template name="format_time"/>
    <html>
    <head>
    <style type="text/css">
    <xsl:value-of select="($styles)"/>
    </style>    
    <xsl:if test="($report_format_mode='pdf')">
	    <styles_pdf>
		    <xsl:copy-of select="($styles_pdf)"/>    
	    </styles_pdf>
   	</xsl:if>    
    <title>
        <xsl:value-of select="($toolName)"/><xsl:value-of select="($nbsp)" 
             disable-output-escaping="yes"/><xsl:value-of select="$RES_PARAMETER_REPORT"/><xsl:value-of select="($nbsp)" 
             disable-output-escaping="yes"/>[<xsl:value-of select="($time)"/>]
    </title>
        
    <xsl:if test="not(($report_type) = ($email_report))">
    <script language="JavaScript">
    <xsl:value-of select="($openWin)"/>
    </script>
    <script language="JavaScript">
    <xsl:value-of select="($sortCodingStandards)"/>
    </script>
    <xsl:if test="($functional) > 0">
        <script language="JavaScript">
           	<xsl:copy-of select="($generateHeader)" />       
            <xsl:value-of select="($showDetailedMessage)"/>
        </script>
        <script language="JavaScript">
        	<xsl:copy-of select="($generateHeader)" />
            <xsl:value-of select="($showTrafficLogWithIterations)" />
        </script>
        <script language="JavaScript">
        	<xsl:copy-of select="($generateHeader)" />
            <xsl:value-of select="($showTrafficLog)"/>
        </script>
        <script language="JavaScript">
        	<xsl:copy-of select="($generateHeader)" />
            <xsl:value-of select="($toggleTestDetails)" />
        </script>
    </xsl:if>
                    
    <script language="JavaScript">
    <xsl:value-of select="($displayTree)"/>
    <xsl:value-of select="($expandSAViolations)"/>
    </script>
    </xsl:if>
    </head>
    <body bgcolor="{$body_color}">             
	<table width='100%' cellpadding='0' cellspacing='0'>
	<xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
	<tr><td>
    <xsl:call-template name="header_image"/>
    
    <table width='100%' style="padding-left:25px;padding-right:25px;padding-bottom:25px;padding-top:0px" cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr>
    <td align="center">
    <!--saxon:assign name="dev_errors" select="($dev_errors='true') or ($run='gui')"/>
    <xsl:comment>host.name="<xsl:value-of select="($host_name)"/>"</xsl:comment-->

    <saxon:assign name="globalDummy" select="execdetails:initExtension('CppTestExecutionDetailsProvider', '')"/>

    <!-- print header menu -->    
    <xsl:call-template name="menu"/>

	<table width='100%' class="singleborder_blue" style="padding-left:25px;padding-right:25px;padding-bottom:25px;padding-top:5px" cellspacing='0' bgcolor="#FFFFFF" bordercolor="{$blueborder_color}">
	<xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
	<tr><td>
	<xsl:if test="not($send_links_only_mode = $links) or not(($report_type) = ($email_report))">
	<xsl:if test="$report.setup.problems='top'">
    	<xsl:call-template name="display_build_errors"/>
    </xsl:if>
    <xsl:call-template name="display_codereview"/>    
    <xsl:call-template name="display_standards"/>    
    <xsl:call-template name="display_metrics"/>    
    <xsl:call-template name="display_functional">
        <xsl:with-param name="isFunctional">true</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="display_functional">
        <xsl:with-param name="isFunctional">false</xsl:with-param>
    </xsl:call-template>
    <xsl:call-template name="display_generation"/>
    <xsl:call-template name="display_execution"/>
    <xsl:call-template name="execution_details_reports"/>
    <xsl:call-template name="display_goals"/>
    <xsl:call-template name="display_statistics"/>
    <xsl:if test="$report.setup.problems='bottom'">
    	<xsl:call-template name="display_build_errors"/>
    </xsl:if>
    </xsl:if>
    <br/>  
    </td></tr> 
    </table>
    <!-- print footer -->
    <xsl:if test="not($report_type = $email_report)">
    <script language="JavaScript">
    <xsl:value-of select="($init)"/>
    </script>
    </xsl:if>
    </td>
    </tr>
    <!-- xsl:call-template name="footer_image"/>  -->
    </table>
    <xsl:call-template name="footer">
    	<xsl:with-param name="include_params">true</xsl:with-param>
    </xsl:call-template>
    </td></tr></table>
    </body>
    </html>

    <!-- generate HTML reports for developers  -->
    <xsl:if test="($coding_standards) > 0 or ($execution) > 0 or ($generation) > 0 or ($codereview) > 0 or ($functional) or ($change_advisor)">
       <xsl:call-template name="generate_developers_reports"/>
    </xsl:if>
    <xsl:call-template name="kill_details_server" />
    </xsl:template>
 
    <!-- =================  Generate developers reports ============================ -->
    
    <xsl:template name="generate_developers_reports">
        <xsl:for-each select="/ResultsSession/Authors/Author">
        
          <xsl:call-template name="developer_html_report">
             <xsl:with-param name="auth" select="@name"/>
             <xsl:with-param name="authid" select="@id"/>
             <xsl:with-param name="authidx" select="position()"/>
          </xsl:call-template>

       </xsl:for-each>    
    </xsl:template>

    <!-- ========================== Generate HTML report for developer ===================== -->
    
    <xsl:template name="developer_html_report">
    <xsl:param name="auth"/>
    <xsl:param name="authid"/>
    <xsl:param name="authidx"/>
    
 	<saxon:assign name="first_back_to_top">true</saxon:assign>

    <xsl:variable name="author_test_classes" 
        select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)])"/>
    <xsl:variable name="author_test_cases" 
        select="count(/ResultsSession/Generation/GenerationInformations/GenerationInfo[@auth=($auth)]/TestCaseList/TestCase)"/>
        
    <xsl:variable name="author_cs_errors" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true')])"/>
    <xsl:variable name="author_urgent_cs_errors" 
        select="count(/ResultsSession/CodingStandards/StdViols/*[@auth=($auth) and not(@supp='true') and @urgent='true'])"/>
    <xsl:variable name="author_cs_suppr_msgs"
                select="sum(/ResultsSession/CodingStandards/Supps/Supp[@suppAuth=($auth)]/@suppCount)"/>
        
    <xsl:variable name="author_func_errors"
        select="count(/ResultsSession/FunctionalTests/FuncViols/*[@auth=($auth) and not(@supp='true')])"/>
        
    <xsl:variable name="author_change_impacts"
        select="count(/ResultsSession/ChangeAdvisor/ChangeImpacts/*[@auth=($auth) and not(@supp='true')])"/>
        
    <xsl:variable name="author_exec_errors" 
	    select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth)])"/>
    <xsl:variable name="author_exec_urgent_errors" 
        select="count(/ResultsSession/Exec/ExecViols/*[@auth=($auth) and @urgent='true'])"/>

	<xsl:variable name="active_user_cr_created_tasks" 
	        select="count(/ResultsSession/CodeReview/ScannerReviews/Review/CreatedTasks/Task[@owner=($auth) and @new='true' and @active='true'])"/>
	<xsl:variable name="active_user_cr_pending_tasks" 
	        select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[@owner=($auth) and (@role='REVIEWER' or @role='OWNER') and @active='true'])"/>
	<xsl:variable name="active_user_cr_monitor_tasks" 
	        select="count(/ResultsSession/CodeReview/ScannerReviews/Review/Tasks/Task[@owner=($auth) and @role='QAMANAGER' and @active='true'])"/>
    
    <xsl:variable name="author_html" saxon:assignable="yes" select="concat($output_dir,$dev_reports_prefix,$authid,'.html')"/>

    <!--xsl:if test="($report_type) = ($email_report)">
    <saxon:assign name="author_html" select="concat($output_dir,$auth,'_email','.html')"/>
    </xsl:if>
    <xsl:if test="($report_type) = ($tcm_report)">
    <saxon:assign name="author_html" select="concat($output_dir,$auth,'_tcm','.html')"/>
    </xsl:if-->
    
    <xsl:if test="($dev_reports = 'true')">
    <xsl:if test="($author_cs_errors > 0) or ($author_exec_errors > 0) 
    	or ($active_user_cr_created_tasks > 0) or ($active_user_cr_pending_tasks > 0) or ($active_user_cr_monitor_tasks > 0)
        or (not($author_urgent_cs_errors > 0) and ($suppr_msgs = 'true') and ($author_cs_suppr_msgs) > 0) or ($author_test_cases > 0)
        or ($author_func_errors) > 0 or ($author_change_impacts) > 0">
    <xsl:document href="{$author_html}">
    <html>    
    <head>
        <xsl:if test="($report_format_mode='pdf')">
	    <styles_pdf>
		    <xsl:copy-of select="($styles_pdf)"/>    
	    </styles_pdf>
   		</xsl:if>
    <style type="text/css">
    <xsl:value-of select="($styles)"/>
    </style>
    
    <title>
    <xsl:value-of select="($auth)"/>  
    <xsl:if test="(($author_cs_errors) > 0) or (not($author_urgent_cs_errors > 0) and ($suppr_msgs = 'true') and ($author_cs_suppr_msgs) > 0)">
        - <xsl:value-of select="$RES_PARAMETER_CODING_STANDARDS_LOWERCASE"/> [ <xsl:value-of select="($author_cs_suppr_msgs)"/> / <xsl:value-of select="($author_cs_errors)"/> / <xsl:value-of select="($author_urgent_cs_errors)"/> ]
    </xsl:if>
    <xsl:if test="($author_func_errors) > 0">
        - <xsl:value-of select="$RES_PARAMETER_FUNCTIONAL_TESTS_LOWERCASE"/> [ <xsl:value-of select="($author_func_errors)"/> ] 
    </xsl:if>
    <xsl:if test="($author_change_impacts) > 0">
        - <xsl:value-of select="$RES_PARAMETER_CHANGE_IMPACTS_LOWERCASE"/> [ <xsl:value-of select="($author_change_impacts)"/> ] 
    </xsl:if>
    <xsl:if test="($author_test_classes) > 0">
        - <xsl:value-of select="$RES_PARAMETER_TEST_GENERATION_LOWERCASE"/> [ <xsl:value-of select="($author_test_cases)"/> ]
    </xsl:if>
    <xsl:if test="($author_exec_errors) > 0">
        - <xsl:value-of select="$RES_PARAMETER_TEST_EXECUTION_LOWERCASE"/> [ <xsl:value-of select="($author_exec_errors)"/> / <xsl:value-of select="($author_exec_urgent_errors)"/> ] 
    </xsl:if>
    </title>
    
    <xsl:if test="not(($report_type) = ($email_report))">
       <xsl:if test="($author_cs_errors) > 0">    
          <script language="JavaScript">
             <xsl:value-of select="($openWin)"/>
          </script>    
          <script language="JavaScript">
             <xsl:value-of select="($sortCodingStandards)"/>
          </script>
       </xsl:if>
       <script language="JavaScript">
           <xsl:copy-of select="($generateHeader)" />
           <xsl:value-of select="($showTrafficLogWithIterations)" />
           <xsl:value-of select="($expandSAViolations)"/>
       </script>
       <xsl:if test="($author_func_errors) > 0">
          <script language="JavaScript">
       		 <xsl:copy-of select="($generateHeader)" />
             <xsl:value-of select="($showDetailedMessage)"/>
          </script>
          <script language="JavaScript">
             <xsl:copy-of select="($generateHeader)" />
             <xsl:value-of select="($showTrafficLog)"/>
          </script>
       </xsl:if>
    </xsl:if>   
    </head>

    <body bgcolor="{$body_color}">
    <table width='100%' cellpadding='0' cellspacing='0'>
	<xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr><td>
    <xsl:call-template name="header_image"/>
	<table width='100%' style="padding-left:25px;padding-right:25px;padding-bottom:25px;padding-top:0px" cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr>
    <td align="center">
    <table width='100%' border='0' cellpadding='0' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr>
    <td align="center">
    <!-- TODO xsl:comment>host.name="<xsl:value-of select="($host_name)"/>"</xsl:comment -->

    <xsl:call-template name="menu">
    	<xsl:with-param name="auth" select="($auth)"/>
    	<xsl:with-param name="authid" select="($authid)"/>
    </xsl:call-template>
    <table width='100%' class="singleborder_blue" style="padding-left:25px;padding-right:25px;padding-bottom:25px;padding-top:5px" cellspacing='0' bgcolor="#FFFFFF" bordercolor="{$blueborder_color}">
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
	<tr><td>
    <xsl:if test="not($send_links_only_mode = $links) or not(($report_type) = ($email_report))">
    <xsl:if test="not($report_format_mode='pdf')">
    <!-- xsl:variable name="individualMenus">
        <xsl:if test="($active_user_cr_created_tasks > 0) or ($active_user_cr_pending_tasks > 0) or ($active_user_cr_monitor_tasks > 0)">
        <td align="center" bgcolor="{$cs_bcolor}">
            <a class="black_link" href="#cr_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_CODEREVIEW"/></b></a>
        </td>
        </xsl:if>
        <xsl:if test="(($author_cs_errors) > 0) or (not($author_urgent_cs_errors > 0) and ($report.suppressed_msgs = 'true') and ($author_cs_suppr_msgs) > 0)">
        <td align="center" bgcolor="{$cs_bcolor}">
            <a class="black_link" href="#cst_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_CODING_STANDARDS"/></b></a>

        </td>
        </xsl:if>
        <xsl:if test="(($author_func_errors) > 0)">
        <td align="center" bgcolor="{$func_bcolor}">
            <a class="black_link" href="#func_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_FUNCTIONAL_TESTS"/></b></a>
        </td>
        </xsl:if>
        <xsl:if test="(($author_change_impacts) > 0)">
        <td align="center" bgcolor="{$func_bcolor}">
            <a class="black_link" href="#change_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_CHANGE_IMPACT"/></b></a>
        </td>
        </xsl:if>
        <xsl:if test="($author_test_classes) > 0">        
        <td align="center" bgcolor="{$exec_bcolor}">
            <a class="black_link" href="#tgt_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_TEST_GENERATION"/></b></a>

        </td>        
        </xsl:if>
        <xsl:if test="($author_exec_errors) > 0">
        <td align="center" bgcolor="{$exec_bcolor}">
            <a class="black_link" href="#tet_{$auth}"><b><xsl:value-of select="$RES_PARAMETER_TEST_EXECUTION"/></b></a>

        </td>
        </xsl:if>
    </xsl:variable -->
    <!-- xsl:if test="count(saxon:node-set($individualMenus)/td) > 1">
    <table width='{$width}' border='1' bordercolor='#999999' cellpadding='0' cellspacing='0'>
        <tr>
        <xsl:if test="string-length($test_config_name) = 0">
            <td width="16%" align="center">
                <font class="time"><xsl:value-of select="($time)"/></font>
            </td>
        </xsl:if>
        <xsl:copy-of select="$individualMenus"/>
        </tr>
    </table>
    <br/>
    </xsl:if -->
    </xsl:if>
    </xsl:if>    
	
	<xsl:if test="not($send_links_only_mode = $links) or not(($report_type) = ($email_report))">
    <!-- code review section -->   
    
    <xsl:if test="($active_user_cr_created_tasks > 0) or ($active_user_cr_pending_tasks > 0) or ($active_user_cr_monitor_tasks > 0)">
    <xsl:call-template name="codereview_header">
    <xsl:with-param name="ref" select="concat('cr_',$auth)"/>  
    </xsl:call-template>
    <br/>
          
    <xsl:call-template name="codereview_author_details_info">
	    <xsl:with-param name="auth" select="($auth)"/>
        <xsl:with-param name="authid" select="($authid)"/>
    </xsl:call-template>
    </xsl:if>       
    
    <!-- coding standards section -->   

    <xsl:if test="(($author_cs_errors) > 0) or (not($author_urgent_cs_errors > 0) and ($suppr_msgs = 'true') and ($author_cs_suppr_msgs) > 0)">
    
    <xsl:call-template name="cs_header">
    <xsl:with-param name="ref" select="concat('cst_',$auth)"/>  
    </xsl:call-template>
    <br/>   
    
    <xsl:call-template name="standards_author_details_info">
        <xsl:with-param name="auth" select="($auth)"/>
        <xsl:with-param name="authid" select="($authid)"/>
        <xsl:with-param name="authidx" select="($authidx)"/>
        <xsl:with-param name="author_cs_errors" select="($author_cs_errors)"/>
        <xsl:with-param name="author_urgent_cs_errors" select="($author_urgent_cs_errors)"/>
        <xsl:with-param name="author_cs_suppr_msgs" select="($author_cs_suppr_msgs)"/>
    </xsl:call-template>
    
    <xsl:if test="($suppr_msgs = 'true') and ($author_cs_suppr_msgs) > 0">
    <xsl:call-template name="supp_messages">
    <xsl:with-param name="auth" select="$auth"/>
    </xsl:call-template>    
        
    </xsl:if>
    </xsl:if>
    
    <!-- functional tests section -->
    <xsl:if test="(($func_errors_nmb) > 0)">
        <xsl:call-template name="func_header">
            <xsl:with-param name="ref" select="concat('func_',$auth)" />
            <xsl:with-param name="isFunctional">true</xsl:with-param>
        </xsl:call-template>

        <br/>
        <table width='{$width}' border='0' bordercolor='{$func_bdrcolor}'
            cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">20% 70% 10%</xsl:attribute>
        </xsl:if>
            <xsl:call-template name="func_summary_details">
                <xsl:with-param name="auth" select="($auth)" />
                <xsl:with-param name="authid" select="($authid)" />
                <xsl:with-param name="isFunctional">true</xsl:with-param>
            </xsl:call-template>
        </table>
    </xsl:if>
    
    <!-- change impacts section -->
    <xsl:if test="(($change_impacts_nmb) > 0)">
        <xsl:call-template name="func_header">
            <xsl:with-param name="ref" select="concat('change_',$auth)" />
            <xsl:with-param name="isFunctional">false</xsl:with-param>
        </xsl:call-template>

        <br/>
        <table width='{$width}' border='0' bordercolor='{$func_bdrcolor}'
            cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">20% 80%</xsl:attribute>
        </xsl:if>
            <xsl:call-template name="func_summary_details">
                <xsl:with-param name="auth" select="($auth)" />
                <xsl:with-param name="authid" select="($authid)" />
                <xsl:with-param name="isFunctional">false</xsl:with-param>
            </xsl:call-template>
        </table>
    </xsl:if>
    
    <!-- test generation section -->       
    <xsl:if test="($author_test_classes) > 0">
    <xsl:if test="($author_exec_errors) > 0 or ($author_cs_errors) > 0">
    <br/>
    </xsl:if>
    <xsl:call-template name="tg_header">
    <xsl:with-param name="ref" select="concat('tgt_',$auth)"/>  
    </xsl:call-template>
    <br/>
    <table width='{$width}' border='0' bordercolor='{$exec_bdrcolor}' cellpadding='0' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">80% 10% 10%</xsl:attribute>
        </xsl:if>
    <xsl:call-template name="tg_author_details_info">
    <xsl:with-param name="auth" select="($auth)"/>
    <xsl:with-param name="mode">single</xsl:with-param>
    </xsl:call-template>
    </table>
    </xsl:if>	

    <!-- test execution section -->   
    
    <xsl:if test="($author_exec_errors) > 0">
    <xsl:if test="($author_cs_errors) > 0">
    <br/>
    </xsl:if>
    <xsl:call-template name="exec_header">
    <xsl:with-param name="ref" select="concat('tet_',$auth)"/>  
    </xsl:call-template>
    <br/>
    <xsl:call-template name="execution_author_details_info">
        <xsl:with-param name="auth" select="($auth)"/>
        <xsl:with-param name="authid" select="($authid)"/>
        <xsl:with-param name="authidx" select="($authidx)"/>
        <xsl:with-param name="author_exec_errors" select="($author_exec_errors)"/>
        <xsl:with-param name="author_exec_urgent_errors" select="($author_exec_urgent_errors)"/>
    </xsl:call-template>
    </xsl:if>    
    </xsl:if>    	
    <!-- print footer -->
    <br/>
        
    <xsl:if test="not($report_type = $email_report)">
    <script language="JavaScript">
    <xsl:value-of select="($init)"/>
    </script>
    </xsl:if>
    </td>
    </tr>
    <!-- xsl:call-template name="footer_image"/> -->
    </table>
    </td></tr>
    </table>
    <xsl:call-template name="footer">
    	<xsl:with-param name="include_params">false</xsl:with-param>
    </xsl:call-template>
    </td>
    </tr>
    </table>
    </td></tr></table>
    </body>
    </html>
    </xsl:document>
    </xsl:if>
    </xsl:if>
    </xsl:template>
        
    <!-- =================  print menu ============================ -->
    
    <xsl:template name="menu">
    <xsl:param name="auth"/>    
    <xsl:param name="authid"/>
    
    <table width="{$width}" border="0" cellpadding="0" cellspacing="0">
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">20% 60% 20%</xsl:attribute>
    </xsl:if>
    <tr>
    <td style="padding-left:20px" align="left" width ="20%">
	    <xsl:if test="not($send_links_only_mode = $links) or not(($report_type) = ($email_report))">
	    <xsl:if test="$report_format_mode='html'">
	    <xsl:variable name="individualMenus">
	    	<xsl:if test="$send_links_only_mode='top'">    	
	        	<tr><xsl:call-template name="display_build_errors_menu"/></tr>
	    	</xsl:if>
	        <!--xsl:call-template name="display_metrics_menu"/-->
	        <tr>
       			<xsl:call-template name="display_codereview_menu">
					<xsl:with-param name="auth" select="$auth"/>
				</xsl:call-template>
	        </tr>
	        <tr>				
       			<xsl:call-template name="display_standards_menu">
       				<xsl:with-param name="auth" select="$auth"/>
       			</xsl:call-template>
	        </tr>
	        <tr>            	
        		<xsl:call-template name="display_functional_menu">
	            	<xsl:with-param name="isFunctional">true</xsl:with-param>
       				<xsl:with-param name="auth" select="$auth"/>
				</xsl:call-template>       			
	        </tr>
	        <tr>
	        	<xsl:call-template name="display_functional_menu">
	            	<xsl:with-param name="isFunctional">false</xsl:with-param>
        			<xsl:with-param name="auth" select="$auth"/>
	        	</xsl:call-template>
        	</tr>
			<tr>
				<xsl:call-template name="display_generation_menu">
        			<xsl:with-param name="auth" select="$auth"/>
				</xsl:call-template>
			</tr>        
	        <tr>
	       		<xsl:call-template name="display_execution_menu">
	       			<xsl:with-param name="auth" select="$auth"/>
	       		</xsl:call-template>
	        </tr>
	        <xsl:if test="not($authid)">
		        <tr><xsl:call-template name="display_goals_menu"/></tr>
		        <tr><xsl:call-template name="display_statistics_menu"/></tr>
	        </xsl:if>
	        
	        <xsl:if test="$report.setup.problems='bottom'">    	    
	        	<tr><xsl:call-template name="display_build_errors_menu"/></tr>
	    	</xsl:if>
	    </xsl:variable>
	    <xsl:if test="count(saxon:node-set($individualMenus)/tr/td) > 1">
	    <table width="{$width}" border="0" cellpadding="0" cellspacing="0">
	        <xsl:if test="($report_format_mode='pdf')">
	            <xsl:attribute name="cols">30% 70%</xsl:attribute>
	        </xsl:if>               
	        <xsl:copy-of select="$individualMenus/tr[count(./td) > 0]"/>
        </table>
	    </xsl:if>
	    </xsl:if>
	    </xsl:if>
    </td>
    <td style="padding:10px" align="center" width ="60%">
	    <table align="center" width="{$width}" border="0" cellpadding="0" cellspacing="0">
	        <xsl:if test="($report_format_mode='pdf')">
	            <xsl:attribute name="cols">100%</xsl:attribute>
	        </xsl:if>
	    <xsl:if test="string-length($test_config_name) > 0">
	    <tr>    
	    	<td align="center">             	
	    		<xsl:if test="string-length($test_config_origin) > 0">
	    			<xsl:value-of select="$test_config_origin"/>:
	    		</xsl:if>
	    		<xsl:if test="string-length($test_config_origin) = 0">
	    			<xsl:value-of select="$RES_PARAMETER_RESULTS_FROM"/>
	    		</xsl:if>
	         	<xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
	          	<b><xsl:value-of select="$test_config_name"/></b>                           
	    	</td>       
	    </tr>
	    </xsl:if>
	    <tr>
	    	<td width="16%" align="center">
		        <font class="time"><xsl:value-of select="($time)"/></font>
		    </td>
	    </tr>
	    </table>
    </td>
    <td style="padding-right:20px" align="right" width ="20%">
    	<xsl:if test="$authid">
	    	<xsl:if test="not($report_type = $tcm_report) and (($tcm_publish) = 'true') and (string-length($tcm_dev_report_url) > 0) and not($report_format_mode='pdf')">
	            
	                <xsl:variable name="tcm_dev_report" select="concat($tcm_server,$tcm_dev_report_url,'&amp;id=',$tcm_dev_reports_prefix,$authid,'.html')"/>                   
	                <a class="blue_link" href="{$tcm_dev_report}"><xsl:value-of select="$RES_PARAMETER_TCM_REPORT"/>                   
	                </a>                         
	            
	        </xsl:if>
	        <xsl:if test="($report_type = $tcm_report) and (($tcm_publish) = 'true') and (string-length($tcm_report_url) > 0) and not($report_format_mode='pdf')">
	            
	                <xsl:variable name="tcm_mng_report" select="concat($tcm_server,$tcm_report_url)"/>
	                <a class="blue_link" href="{$tcm_mng_report}"><xsl:value-of select="$RES_PARAMETER_TCM_MANAGER_REPORT"/></a>    
	                                
	        </xsl:if> 
    	</xsl:if>    	
        <xsl:if test="not($authid)">
	        <xsl:if test="not($report_type = $tcm_report) and (($tcm_publish) = 'true') and (string-length($tcm_report_url) > 0) and not($report_format_mode='pdf')">		       
            	<xsl:variable name="tcm_mng_report" select="concat($tcm_server,$tcm_report_url)"/>        	
            	<a class="blue_link" href="{$tcm_mng_report}"><xsl:value-of select="$RES_PARAMETER_TCM_REPORT"/></a>		       
		   </xsl:if>
        </xsl:if>
        
    </td>
    </tr>

    </table>    
    </xsl:template>
    
    <!-- =================  print footer ============================ -->
    
    <xsl:template name="footer">
    <xsl:param name="include_params"/>
        
    <xsl:if test="$include_params='true' and (string-length($test_params) > 0)">

    <table style="padding-right:25px;padding-left:25px"  width='100%' cellspacing='0'>
    <xsl:if test="($report_format_mode='pdf')">
        <xsl:attribute name="cols">100%</xsl:attribute>
    </xsl:if>
    <tr>
    <td>
            <table width="{$width}" class="singleborder_blue" bgcolor="#FFFFFF" bordercolor='{$blueborder_color}' cellspacing="0" align="center" rules="none">
                <xsl:if test="($report_format_mode='pdf')">
                    <xsl:attribute name="cols">100%</xsl:attribute>
                </xsl:if>
                <tr>
                    <td bgcolor="#FFFFFF" align="center">
                        <div class="small_header">Test Parameters</div> 
                    </td>
                </tr>
                <tr>
                    <td style="padding-right:25px;padding-left:25px;padding-top:4px;padding-bottom:4px" bgcolor="#FFFFFF" align="left">
                    	<table class="doubleborder" width="100%" bordercolor="{$berr_bdrcolor}" cellpadding="4" cellspacing="0" align="center">
                    	<xsl:if test="($report_format_mode='pdf')">
		                    <xsl:attribute name="cols">100%</xsl:attribute>
		                </xsl:if>
                    	<tr>
                    		<td bgcolor="#FFFFFF" align="left">
                    			<div id="paramsHeader"><xsl:value-of select="$test_params"/></div>
                    		</td>
                		</tr>
            			</table>
                    </td>
                </tr>
            </table>
    </td>
    </tr>
    </table>
            <br /> 
        </xsl:if>
        
    <table width='100%' bgcolor="{$footer_color}" border='0' bordercolor='#999999' cellpadding='10' cellspacing='0'>
        <xsl:if test="($report_format_mode='pdf')">
            <xsl:attribute name="cols">100%</xsl:attribute>
        </xsl:if>
    <tr>
    <td align="center"> 
    <font class="white">
    <xsl:value-of select="($copy)" disable-output-escaping="yes"/>
        <xsl:value-of select="$RES_PARAMETER_PARASOFT"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($toolName)"/><!--xsl:value-of select="($copy)" disable-output-escaping="yes"/-->
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:value-of select="($toolVer)"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
        <xsl:value-of select="$RES_PARAMETER_REPORTIMNG_SYSTEM"/>
    <xsl:value-of select="($nbsp)" disable-output-escaping="yes"/>
    <xsl:if test="string-length($os_name) > 0">   
        <xsl:value-of select="$RES_PARAMETER_OS"/> <xsl:value-of select="($os_name)"/>
    </xsl:if>   
    </font> 
    </td>
    </tr>
    </table>
    </xsl:template> 

    <!-- ==============  import_errs  ====================  -->
    
    <xsl:template name="import_errs">
        <xsl:value-of select="$RES_PARAMETER_PUSH_BUTTON_INFO"/> 
    </xsl:template>

    <!-- =================  send signal to kill details server  ============================ -->

    <xsl:template name="kill_details_server">
        <saxon:assign name="globalDummy" select="execdetails:finalizeExtension('')"/>
        <xsl:variable name="finalizeExecDetailsServer" select="execdetails:killDetailsServer()"/>
    </xsl:template>
</xsl:stylesheet>
